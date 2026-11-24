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

#include "activity_for_person.hpp"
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
constexpr std::size_t MINUTES_PER_DAY = 1440;
constexpr std::size_t MINUTES_PER_WEEK = 8 * MINUTES_PER_DAY;
constexpr std::size_t TYPES = mobility::ActivityTracker::TYPE_COUNT;

struct ScheduleStatistics {
    std::array<std::array<std::uint64_t, MINUTES_PER_DAY + 1>, TYPES> durations{};
    std::array<std::array<std::uint64_t, MINUTES_PER_WEEK>, TYPES> starts{};

    void record(const mobility::Activity& activity) {
        if (activity.type == ActivityType::HOME)
            return;

        const auto t = static_cast<std::size_t>(activity.type);
        if (t >= TYPES)
            return;

        const int duration = activity.duration;
        const int start = activity.start;

        if (duration < 0 || duration > MINUTES_PER_DAY ||
            start < 0 || start >= MINUTES_PER_WEEK)
            throw std::out_of_range("Activity duration or start outside statistics range");

        ++durations[t][duration];
        ++starts[t][start];
    }

    void merge(const ScheduleStatistics& other) {
        for (std::size_t t = 0; t < TYPES; ++t) {
            for (std::size_t m = 0; m <= MINUTES_PER_DAY; ++m)
                durations[t][m] += other.durations[t][m];

            for (std::size_t m = 0; m < MINUTES_PER_WEEK; ++m)
                starts[t][m] += other.starts[t][m];
        }
    }

    void exportCsv(const std::filesystem::path& outputDir) const {
        create_directories(outputDir);

        constexpr std::array<const char*, TYPES> names{
            "WORK", "LEISURE", "SHOPPING",
            "TRANSPORT", "HOME", "EDUCATION"
        };

        std::ofstream durationFile(outputDir / "duration_statistics.csv");
        std::ofstream startFile(outputDir / "start_statistics.csv");

        if (!durationFile || !startFile)
            throw std::runtime_error("Cannot open statistics files");

        durationFile << "metric,activity_type,minute,count\n";
        startFile << "metric,activity_type,minute,count\n";

        for (std::size_t t = 0; t < TYPES; ++t) {
            if (t == static_cast<std::size_t>(ActivityType::HOME))
                continue;

            for (std::size_t m = 0; m <= MINUTES_PER_DAY; ++m) {
                durationFile << "duration," << names[t] << ','
                             << m << ',' << durations[t][m] << '\n';
            }

            for (std::size_t m = 0; m < MINUTES_PER_WEEK; ++m) {
                startFile << "start," << names[t] << ','
                          << m << ',' << starts[t][m] << '\n';
            }
        }
    }
};
bool none_is_unassigned(const mobility::MobilityWeek &week) {
    return std::ranges::none_of(week.activities, [](const auto &item) {
        return item.type == ActivityType::UNASSIGNED;
    });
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
    constexpr std::size_t N = 1'000'000;

    const unsigned workerCount =1;
        // std::max(1u, std::thread::hardware_concurrency());

    // Generate inputs outside the timed section.
    PCG32 inputRng{42};

    std::vector<Person> persons;
    std::vector<Household> households;

    persons.reserve(N);
    households.reserve(N);

    for (std::size_t i = 0; i < N; ++i) {
        auto x = Person::random(inputRng);
        x.validate();
        persons.push_back(x);
        auto household = Household::random(inputRng);
        household.validate();
        households.push_back(household);
    }

    std::vector<std::thread> workers;
    workers.reserve(workerCount);

    // One statistics collector per worker.
    // Heap allocation avoids placing large arrays on thread stacks.
    std::vector<ScheduleStatistics> statistics(workerCount);

    std::vector<std::uint64_t> activityCounts(workerCount, 0);
    std::vector<std::uint64_t> checksums(workerCount, 0);
    std::vector<std::exception_ptr> errors(workerCount);

    const auto start = std::chrono::steady_clock::now();

    for (unsigned workerId = 0; workerId < workerCount; ++workerId) {
        workers.emplace_back([&, workerId] {
            try {
                std::mt19937 rng{42u + workerId};

                auto& stats = statistics[workerId];

                std::uint64_t localChecksum = 0;
                std::uint64_t localActivityCount = 0;

                for (std::size_t i = workerId; i < N; i += workerCount) {
                    auto week = generate_person(
                        persons[i], households[i], rng
                    );

                    for (const auto& activity : week.activities) {
                        stats.record(activity);

                        localChecksum +=
                            static_cast<std::uint64_t>(activity.type) +
                            static_cast<std::uint64_t>(activity.start + 1) * 31 +
                            static_cast<std::uint64_t>(activity.duration) * 997;
                    }

                    localActivityCount += week.activities.size();
                }

                checksums[workerId] = localChecksum;
                activityCounts[workerId] = localActivityCount;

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

    std::uint64_t totalActivities = 0;
    std::uint64_t checksum = 0;

    for (unsigned workerId = 0; workerId < workerCount; ++workerId) {
        totalActivities += activityCounts[workerId];
        checksum += checksums[workerId];
    }

    // Merge and export outside the timed section.
    ScheduleStatistics combined;

    for (const auto& stats : statistics)
        combined.merge(stats);

    combined.exportCsv("statistics_cpp");

    std::cout << "Workers: " << workerCount << '\n';
    std::cout << "Persons: " << N << '\n';
    std::cout << "Activities: " << totalActivities << '\n';
    std::cout << "Checksum: " << checksum << '\n';
    std::cout << "Total: " << seconds << " s\n";
    std::cout << "Per person: " << seconds * 1e6 / N << " us\n";
    std::cout << "Throughput: " << N / seconds << " persons/s\n";

    for (const auto& [model, log]: choiceLogs()) {
        std::cout << model << ":\n";

        std::cout << " Choices:\n";
        for (std::size_t i = 0; i < log.choices.size(); ++i) {
            std:: cout << "    " << i << ": " << log.choices[i] << '\n';
        }
        std::cout << " Input ranges:\n";
        for (const auto& [range, count]: log.ranges) {
            std::cout << "    [" << range.first << ", " << range.second << "): " << count << '\n';
        }
    }
}

// int main() {
//     constexpr std::size_t N = 1'000'000;
//
//     // Generate inputs outside the timed section.
//     PCG32 inputRng{42};
//
//     std::vector<Person> persons;
//     std::vector<Household> households;
//
//     persons.reserve(N);
//     households.reserve(N);
//
//     for (std::size_t i = 0; i < N; ++i) {
//         auto person = Person::random(inputRng);
//         person.validate();
//         persons.push_back(person);
//
//         auto household = Household::random(inputRng);
//         household.validate();
//         households.push_back(household);
//     }
//
//     std::mt19937 rng{42};
//
//     ScheduleStatistics statistics;
//
//     std::uint64_t checksum = 0;
//     std::uint64_t totalActivities = 0;
//
//     const auto start = std::chrono::steady_clock::now();
//
//     for (std::size_t i = 0; i < N; ++i) {
//         auto week = generate_person(
//             persons[i], households[i], rng
//         );
//
//         for (const auto& activity : week.activities) {
//             statistics.record(activity);
//
//             checksum +=
//                 static_cast<std::uint64_t>(activity.type) +
//                 static_cast<std::uint64_t>(activity.start + 1) * 31 +
//                 static_cast<std::uint64_t>(activity.duration) * 997;
//         }
//
//         totalActivities += week.activities.size();
//     }
//
//     const double seconds = std::chrono::duration<double>(
//         std::chrono::steady_clock::now() - start
//     ).count();
//
//     // Export outside the timed section.
//     statistics.exportCsv("statistics_cpp");
//
//     std::cout << "Workers: 1\n";
//     std::cout << "Persons: " << N << '\n';
//     std::cout << "Activities: " << totalActivities << '\n';
//     std::cout << "Checksum: " << checksum << '\n';
//     std::cout << "Total: " << seconds << " s\n";
//     std::cout << "Per person: " << seconds * 1e6 / N << " us\n";
//     std::cout << "Throughput: " << N / seconds << " persons/s\n";
//
//     for (const auto& [model, counts] : choiceLogs()) {
//         std::cout << model << ":\n";
//
//         for (std::size_t i = 0; i < counts.size(); ++i)
//             std::cout << "  Choice " << i << ": " << counts[i] << '\n';
//     }
// }


// int main() {
//     constexpr std::size_t N = 10'000'000;
//     constexpr std::size_t BUFFER_SIZE = 1 << 20;
//     const unsigned workerCount = std::max(1u, std::thread::hardware_concurrency());
//     // Temporary directory, removed on exit.
//     const auto outputDir = fs::temp_directory_path() /
//         ("actitopp-benchmark-" +
//          std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
//
//     fs::create_directories(outputDir);
//
//     std::mt19937 inputRng{42};
//     // PCG32 inputRng{42};
//
//     std::vector<Person> persons;
//     std::vector<Household> households;
//
//     persons.reserve(N);
//     households.reserve(N);
//
//     for (std::size_t i = 0; i < N; ++i) {
//         persons.push_back(Person::random(inputRng));
//         households.push_back(Household::random(inputRng));
//     }
//     std::uint64_t checksum = 0;
//
//     std::vector<std::thread> workers;
//     std::vector<std::uint64_t> activityCounts(workerCount, 0);
//     std::vector<std::exception_ptr> errors(workerCount);
//
//     const auto start = std::chrono::steady_clock::now();
//     for (unsigned workerId = 0; workerId < workerCount; ++workerId) {
//         workers.emplace_back([&, workerId] {
//             try {
//                 std::mt19937 rng{42u + workerId};
//
//                 std::ofstream out(
//                     outputDir / ("schedules_" + std::to_string(workerId) + ".csv"),
//                     std::ios::binary
//                 );
//                 if (!out)
//                     throw std::runtime_error("Cannot open output file");
//
//                 std::string buffer;
//                 buffer.reserve(BUFFER_SIZE);
//
//                 out << "person_id,activity_id,type,start,duration\n";
//
//                 for (std::size_t i = workerId; i < N; i += workerCount) {
//                     auto week = generate_person(persons[i], households[i], rng);
//
//                     for (std::size_t a = 0; a < week.activities.size(); ++a) {
//                         const auto& activity = week.activities[a];
//
//                         buffer += std::to_string(i) + ','
//                                 + std::to_string(a) + ','
//                                 + std::to_string(static_cast<int>(activity.type)) + ','
//                                 + std::to_string(activity.start) + ','
//                                 + std::to_string(activity.duration) + '\n';
//                     }
//
//                     activityCounts[workerId] += week.activities.size();
//
//                     if (buffer.size() >= BUFFER_SIZE) {
//                         out.write(buffer.data(), static_cast<std::streamsize>(buffer.size()));
//                         buffer.clear();
//                     }
//                 }
//
//                 out.write(buffer.data(), static_cast<std::streamsize>(buffer.size()));
//                 out.close();
//
//                 if (!out)
//                     throw std::runtime_error("Output write failed");
//
//             } catch (...) {
//                 errors[workerId] = std::current_exception();
//             }
//         });
//     }
//
//     for (auto& worker : workers)
//         worker.join();
//
//     for (const auto& error : errors)
//         if (error)
//             std::rethrow_exception(error);
//
//     const double seconds = std::chrono::duration<double>(
//         std::chrono::steady_clock::now() - start
//     ).count();
//     fs::copy_file(
//         outputDir / "schedules_0.csv",
//         "schedules_sample.csv",
//         fs::copy_options::overwrite_existing
//     );
//     std::uint64_t totalActivities = 0;
//     for (auto count : activityCounts)
//         totalActivities += count;
//
//     std::cout << "Workers: " << workerCount << '\n';
//     std::cout << "Persons: " << N << '\n';
//     std::cout << "Activities: " << totalActivities << '\n';
//     std::cout << "Total: " << seconds << " s\n";
//     std::cout << "Per person: " << seconds * 1e6 / N << " us\n";
//     std::cout << "Throughput: " << N / seconds << " persons/s\n";
// }

// int main() {
//     constexpr std::size_t N = 10'000'000;
//
//     const unsigned workerCount =
//         std::max(1u, std::thread::hardware_concurrency());
//
//     // Generate inputs outside the timed section.
//     PCG32 inputRng{42};
//
//     std::vector<Person> persons;
//     std::vector<Household> households;
//
//     persons.reserve(N);
//     households.reserve(N);
//
//     for (std::size_t i = 0; i < N; ++i) {
//         persons.push_back(Person::random(inputRng));
//         households.push_back(Household::random(inputRng));
//     }
//
//     std::vector<std::thread> workers;
//     workers.reserve(workerCount);
//
//     std::vector<std::uint64_t> activityCounts(workerCount, 0);
//     std::vector<std::uint64_t> checksums(workerCount, 0);
//     std::vector<std::exception_ptr> errors(workerCount);
//
//     const auto start = std::chrono::steady_clock::now();
//
//     for (unsigned workerId = 0; workerId < workerCount; ++workerId) {
//         workers.emplace_back([&, workerId] {
//             try {
//                 std::mt19937 rng{42u + workerId};
//
//                 std::uint64_t localChecksum = 0;
//                 std::uint64_t localActivityCount = 0;
//
//                 for (std::size_t i = workerId; i < N; i += workerCount) {
//                     auto week = generate_person(
//                         persons[i], households[i], rng
//                     );
//
//                     for (const auto& activity : week.activities) {
//                         localChecksum +=
//                             static_cast<std::uint64_t>(activity.type) +
//                             static_cast<std::uint64_t>(activity.start + 1) * 31 +
//                             static_cast<std::uint64_t>(activity.duration) * 997;
//                     }
//
//                     localActivityCount += week.activities.size();
//                 }
//
//                 checksums[workerId] = localChecksum;
//                 activityCounts[workerId] = localActivityCount;
//
//             } catch (...) {
//                 errors[workerId] = std::current_exception();
//             }
//         });
//     }
//
//     for (auto& worker : workers)
//         worker.join();
//
//     for (const auto& error : errors) {
//         if (error)
//             std::rethrow_exception(error);
//     }
//
//     const double seconds = std::chrono::duration<double>(
//         std::chrono::steady_clock::now() - start
//     ).count();
//
//     std::uint64_t totalActivities = 0;
//     std::uint64_t checksum = 0;
//
//     for (unsigned workerId = 0; workerId < workerCount; ++workerId) {
//         totalActivities += activityCounts[workerId];
//         checksum += checksums[workerId];
//     }
//
//     std::cout << "Workers: " << workerCount << '\n';
//     std::cout << "Persons: " << N << '\n';
//     std::cout << "Activities: " << totalActivities << '\n';
//     std::cout << "Checksum: " << checksum << '\n';
//     std::cout << "Total: " << seconds << " s\n";
//     std::cout << "Per person: " << seconds * 1e6 / N << " us\n";
//     std::cout << "Throughput: " << N / seconds << " persons/s\n";
// }