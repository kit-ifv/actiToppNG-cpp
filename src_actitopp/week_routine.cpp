//
// Created by fi7528 on 30.10.2026.
//

#include "week_routine.hpp"

#include <array>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <filesystem>
#include <fstream>

#include "activity_plan_durations.hpp"
#include "activity_plan_starttimes.hpp"
#include "execution/duration_calculator.hpp"
#include "execution/mobility_decisions.hpp"
#include "weekroutine/education_days_utility.hpp"
#include "weekroutine/work_days_utility.hpp"
#include "fastchoice/choice_model.hpp"
#include "weekroutine/avg_activityamount_utility.hpp"
#include "weekroutine/avg_touramount_utility.hpp"
#include "weekroutine/immobile_days_utility.hpp"
#include "weekroutine/leisure_days_utility.hpp"
#include "weekroutine/service_days_utility.hpp"
#include "weekroutine/shopping_days_utility.hpp"
#include "activity_plan_starttimes.hpp"

template<std::uniform_random_bit_generator RNG>
WeekRoutine::WeekRoutine(const Person &person, const Household &household, RNG &rng) {
    static const auto work_day_model = make_logit_choice_model(WorkingDaysUtility{});
    static const auto education_day_model = make_logit_choice_model(EducationDaysUtility{});
    static const auto leisure_day_model = make_logit_choice_model(LeisureDaysUtility{});
    static const auto shopping_day_model = make_logit_choice_model(ShoppingDaysUtility{});
    static const auto service_day_model = make_logit_choice_model(ServiceDaysUtility{});
    static const auto immobile_day_model = make_logit_choice_model(ImmobileDaysUtility{});
    static const auto avg_touramount_model = make_logit_choice_model(TourAmountUtility{});
    static const auto avg_activityamount_model = make_logit_choice_model(ActivityAmountUtility{});

    amountOfWorkingDays = static_cast<int>(work_day_model.select(rng, person, household));
    amountOfEducationDays = static_cast<int>(education_day_model.select(rng, person, *this));
    amountOfLeisureDays = static_cast<int>(leisure_day_model.select(rng, person, household, *this));
    amountOfShoppingDays = static_cast<int>(shopping_day_model.select(rng, person, household, *this));
    amountOfServiceDays = static_cast<int>(service_day_model.select(rng, person, household));
    amountOfImmobileDays = static_cast<int>(immobile_day_model.select(rng, person, household, *this));
    averageAmountOfTours = static_cast<int>(avg_touramount_model.select(rng, person, household));
    averageAmountOfActivities = static_cast<int>(avg_activityamount_model.select(rng, person, household));
}

bool none_is_unassigned(const mobility::MobilityWeek &week) {
    return std::ranges::none_of(week.activities, [](const auto &item) {
        return item.type == ActivityType::UNASSIGNED;
    });
}
template<std::uniform_random_bit_generator RNG>
mobility::MobilityWeek generate_person(const Person& person, const Household& household, RNG& rng) {
    const WeekRoutine routine(person, household, rng);

    mobility::MobilityDecisions decisions{rng};

    mobility::MobilityWeek week = mobility::generate_mobility_week(
        person, household, routine, decisions
    );

    const mobility::TimeBudgets budgets = mobility::generate_time_budgets(
        person, household, routine, week, rng
    );

    mobility::DurationCalculator durationCalculator{rng};

    assert(none_is_unassigned(week));

    mobility::generate_durations(
        person, household, routine,
        durationCalculator, budgets, week
    );

    mobility::StartTimeCalculator startCalculator{rng};

    startCalculator.generate_start_times(
        person, household, routine,
        startCalculator, budgets, week
    );
    return week;
}
class PCG32 {
    uint64_t state_ = 0;
    uint64_t increment_ = 0xda3e39cb94b95bdbULL;

public:
    using result_type = uint32_t;

    explicit PCG32(uint64_t seed) {
        (*this)();
        state_ += seed;
        (*this)();
    }

    static constexpr result_type min() noexcept { return 0; }
    static constexpr result_type max() noexcept {
        return std::numeric_limits<result_type>::max();
    }

    result_type operator()() noexcept {
        const uint64_t old = state_;
        state_ = old * 6364136223846793005ULL + increment_;

        const uint32_t xorshifted =
            static_cast<uint32_t>(((old >> 18u) ^ old) >> 27u);

        const uint32_t rotation =
            static_cast<uint32_t>(old >> 59u);

        return (xorshifted >> rotation) |
               (xorshifted << ((-rotation) & 31u));
    }
};
namespace fs = std::filesystem;
int main() {
    constexpr std::size_t N = 10'000'000;
    constexpr std::size_t BUFFER_SIZE = 1 << 20;
    const unsigned workerCount = std::max(1u, std::thread::hardware_concurrency());
    // Temporary directory, removed on exit.
    const auto outputDir = fs::temp_directory_path() /
        ("actitopp-benchmark-" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));

    fs::create_directories(outputDir);

    // std::mt19937 inputRng{42};
    PCG32 inputRng{42};

    std::vector<Person> persons;
    std::vector<Household> households;

    persons.reserve(N);
    households.reserve(N);

    for (std::size_t i = 0; i < N; ++i) {
        persons.push_back(Person::random(inputRng));
        households.push_back(Household::random(inputRng));
    }
    std::uint64_t checksum = 0;

    std::vector<std::thread> workers;
    std::vector<std::uint64_t> activityCounts(workerCount, 0);
    std::vector<std::exception_ptr> errors(workerCount);

    const auto start = std::chrono::steady_clock::now();
    for (unsigned workerId = 0; workerId < workerCount; ++workerId) {
        workers.emplace_back([&, workerId] {
            try {
                std::mt19937 rng{42u + workerId};

                std::ofstream out(
                    outputDir / ("schedules_" + std::to_string(workerId) + ".csv"),
                    std::ios::binary
                );
                if (!out)
                    throw std::runtime_error("Cannot open output file");

                std::string buffer;
                buffer.reserve(BUFFER_SIZE);

                out << "person_id,activity_id,type,start,duration\n";

                for (std::size_t i = workerId; i < N; i += workerCount) {
                    auto week = generate_person(persons[i], households[i], rng);

                    for (std::size_t a = 0; a < week.activities.size(); ++a) {
                        const auto& activity = week.activities[a];

                        buffer += std::to_string(i) + ','
                                + std::to_string(a) + ','
                                + std::to_string(static_cast<int>(activity.type)) + ','
                                + std::to_string(activity.start) + ','
                                + std::to_string(activity.duration) + '\n';
                    }

                    activityCounts[workerId] += week.activities.size();

                    if (buffer.size() >= BUFFER_SIZE) {
                        out.write(buffer.data(), static_cast<std::streamsize>(buffer.size()));
                        buffer.clear();
                    }
                }

                out.write(buffer.data(), static_cast<std::streamsize>(buffer.size()));
                out.close();

                if (!out)
                    throw std::runtime_error("Output write failed");

            } catch (...) {
                errors[workerId] = std::current_exception();
            }
        });
    }

    for (auto& worker : workers)
        worker.join();

    for (const auto& error : errors)
        if (error)
            std::rethrow_exception(error);

    const double seconds = std::chrono::duration<double>(
        std::chrono::steady_clock::now() - start
    ).count();
    // fs::copy_file(
    //     outputDir / "schedules_0.csv",
    //     "schedules_sample.csv",
    //     fs::copy_options::overwrite_existing
    // );
    std::uint64_t totalActivities = 0;
    for (auto count : activityCounts)
        totalActivities += count;

    std::cout << "Workers: " << workerCount << '\n';
    std::cout << "Persons: " << N << '\n';
    std::cout << "Activities: " << totalActivities << '\n';
    std::cout << "Total: " << seconds << " s\n";
    std::cout << "Per person: " << seconds * 1e6 / N << " us\n";
    std::cout << "Throughput: " << N / seconds << " persons/s\n";
}