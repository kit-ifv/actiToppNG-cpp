#pragma once
#include "activitystarttime/has_preferred_tourstart.hpp"
#include "activitystarttime/use_prefered_tour_start.hpp"
#include "activitystarttime/firsttourhistogram.hpp"
#include "activitystarttime/secondtourhistogram.hpp"
#include "activitystarttime/othertourhistogram.hpp"
#include "histogram_sources/firstTourStartHistograms.hpp"
#include "histogram_sources/secondTourStartHistograms.hpp"
#include "histogram_sources/otherTourStartHistograms.hpp"

namespace mobility {
    struct StartBounds {
        int min;
        int max;

        [[nodiscard]] bool empty() const noexcept {
            return min > max;
        }

        [[nodiscard]] bool contains(int value) const noexcept {
            return min <= value && value <= max;
        }
    };

    struct PreferredTourStart {
        std::size_t histogramIndex;
        int histogramStart;

        // Additional information identifying the preferred
        // histogram is needed here.
    };

    struct StartTimeCalculator {
        std::mt19937 rng{std::random_device{}()};

        // Select one preferred histogram for the entire week.
        // The caller already evaluates HasPreferredTourStartUtility.
        std::optional<PreferredTourStart> preferred_tour_start(
            const Person &person,
            const Household &household,
            const WeekRoutine &routine,
            const TimeBudgets &budgets,
            const MobilityWeek &week
        ) {
            static const auto model = make_logit_choice_model(
                FirstTourStarttimeHistogramUtility{}
            );

            for (const auto &day: week.days) {
                if (!day.mobile())
                    continue;

                const auto &tour = day.tours.front();

                const auto category = model.select(
                    rng, person, week, tour, day
                );

                const int preferredStart =
                        firstTourStartHistograms[category].sample(rng);

                return PreferredTourStart{
                    static_cast<std::size_t>(category),
                    preferredStart
                };
            }

            return std::nullopt;
        }

        // Provisional approximation of the Kotlin check:
        // person.isAnywayEmployed() || person.isinEducation()
        [[nodiscard]]
        bool preference_applicable(
            const Person &person,
            const WeekRoutine &routine
        ) const {
            return routine.amountOfWorkingDays > 0 ||
                   routine.amountOfEducationDays > 0;
        }

        // Time from the beginning of the first mobile activity
        // until arrival at HOME after the tour.
        [[nodiscard]]
        static int occupied_duration(
            const MobilityWeek &week,
            const TourView &tour
        ) {
            int total = 0;

            for (const auto &activity: tour.activities) {
                total += activity.duration;

                const auto index = static_cast<std::size_t>(
                    &activity - week.activities.data()
                );
                total += week.tripDurations[index];
            }

            return total;
        }

        // Returns inclusive, day-relative minute bounds.
        [[nodiscard]] StartBounds
        start_bounds(
            const Person &person,
            const Household &household,
            const WeekRoutine &routine,
            const TimeBudgets &budgets,
            const MobilityWeek &week,
            const DayView &day,
            const TourView &tour
        ) const {
            const int dayStart = static_cast<int>(day.index) * 1440;
            const int dayEnd = dayStart + 1440;

            const auto activityIndex = [&](const Activity &activity) {
                return static_cast<std::size_t>(
                    &activity - week.activities.data()
                );
            };

            // Trip from HOME to the first mobile activity.
            const auto firstIndex = activityIndex(tour.activities.front());
            const int incomingTrip = week.tripDurations[firstIndex - 1];

            const int occupied = occupied_duration(week, tour);

            int lower = dayStart + incomingTrip;
            int upper = dayEnd - occupied;

            // An already scheduled preceding tour must finish
            // before the incoming trip of this tour.
            const auto tourIndex = static_cast<std::size_t>(
                &tour - day.tours.data()
            );

            if (tourIndex > 0) {
                const auto &previous = day.tours[tourIndex - 1];

                // HOME activity immediately after the previous tour.
                const auto homeIndex = activityIndex(previous.activities.back()) + 1;
                const int previousArrival = week.activities[homeIndex].start;

                if (previousArrival >= 0) {
                    lower = std::max(
                        lower,
                        previousArrival + incomingTrip
                    );
                }
            }

            // Also respect an already scheduled following tour.
            if (tourIndex + 1 < day.tours.size()) {
                const auto &next = day.tours[tourIndex + 1];

                const auto nextFirstIndex = activityIndex(
                    next.activities.front()
                );
                const int nextStart = next.activities.front().start;

                if (nextStart >= 0) {
                    const int nextIncomingTrip =
                            week.tripDurations[nextFirstIndex - 1];

                    upper = std::min(
                        upper,
                        nextStart - nextIncomingTrip - occupied
                    );
                }
            }

            return {
                lower - dayStart,
                upper - dayStart
            };
        }

        // A preferred histogram intersects the bounds if at
        // least one supported start time lies within the interval.
        [[nodiscard]]
        bool preferred_intersects(
            const PreferredTourStart &preferred,
            StartBounds bounds
        ) const {
            if (bounds.empty())
                return false;

            const auto &histogram =
                    firstTourStartHistograms[preferred.histogramIndex];

            for (const auto value: histogram.elements) {
                if (bounds.contains(static_cast<int>(value)))
                    return true;
            }

            return false;
        }

        int sample_preferred(
            const PreferredTourStart &preferred,
            StartBounds bounds
        ) {
            if (!preferred_intersects(preferred, bounds)) {
                throw std::logic_error(
                    "Preferred histogram does not intersect start bounds"
                );
            }

            return firstTourStartHistograms[preferred.histogramIndex]
                    .sample(rng, bounds.min, bounds.max);
        }

        // absoluteStart is the start time of the first mobile
        // activity, in minutes since the beginning of the week.
        void assign_tour_start(
            MobilityWeek &week,
            TourView &tour,
            int absoluteStart
        ) const {
            if (tour.activities.empty()) {
                throw std::logic_error(
                    "Cannot assign a start time to an empty tour"
                );
            }

            const auto firstIndex = static_cast<std::size_t>(
                tour.activities.data() - week.activities.data()
            );
            const auto lastIndex = firstIndex + tour.activities.size();

            const int incomingTrip = week.tripDurations[firstIndex - 1];

            // Check whether this tour would depart before the
            // previous HOME activity begins.
            const int previousHomeStart =
                    week.activities[firstIndex - 1].start;

            if (previousHomeStart >= 0 &&
                absoluteStart - incomingTrip < previousHomeStart) {
                throw std::logic_error(
                    "Tour overlaps preceding HOME arrival"
                );
                }

            int current = absoluteStart;

            // Propagate the chosen start through the tour,
            // including travel between its activities.
            for (auto &activity: tour.activities) {
                activity.start = current;

                current += activity.duration;

                const auto index = static_cast<std::size_t>(
                    &activity - week.activities.data()
                );
                current += week.tripDurations[index];
            }

            // The HOME immediately following this tour is
            // shared with the next tour (if one exists).
            auto &home = week.activities[lastIndex];

            if (home.start >= 0 && home.start != current) {
                throw std::logic_error(
                    "Conflicting HOME arrival time"
                );
            }

            home.start = current;
        };

        static void generate_start_times(
            const Person& person,
            const Household& household,
            const WeekRoutine& routine,
            StartTimeCalculator& functions,
            const TimeBudgets& budgets,
            MobilityWeek& week
        ) {
            static const auto hasPreferredModel =
                make_logit_choice_model(HasPreferredTourStartUtility{});

            static const auto usePreferredModel =
                make_logit_choice_model(UsePreferedTourStartUtility{});

            static const auto firstModel =
                make_logit_choice_model(FirstTourStarttimeHistogramUtility{});

            static const auto secondModel =
                make_logit_choice_model(SecondTourStarttimeHistogramUtility{});

            static const auto otherModel =
                make_logit_choice_model(OtherTourStarttimeHistogramUtility{});

            // Once per person/week.
            std::optional<PreferredTourStart> preferred;

            const auto hasPreferred = hasPreferredModel.select(
                functions.rng, person, household, week
            );

            if (hasPreferred == 1) {
                preferred = functions.preferred_tour_start(
                    person, household, routine, budgets, week
                );
            }

            // Pass 1: First tour of each mobile day.
            for (auto& day : week.days) {
                if (!day.mobile())
                    continue;

                auto& tour = day.tours.front();

                const auto bounds = functions.start_bounds(
                    person, household, routine, budgets,
                    week, day, tour
                );

                if (bounds.empty())
                    throw std::logic_error("No feasible first tour start");

                bool usePreferred = false;

                if (preferred) {
                    const auto type = tour.purpose();

                    if ((type == ActivityType::WORK ||
                         type == ActivityType::EDUCATION) &&
                        functions.preference_applicable(person, routine)) {

                        usePreferred = usePreferredModel.select(
                            functions.rng, person, week,
                            preferred->histogramStart, tour, day
                        ) == 1;
                        }
                }

                int start;

                if (usePreferred &&
                    functions.preferred_intersects(*preferred, bounds)) {

                    // Kotlin consumes one random draw even though no
                    // histogram choice is necessary.
                    std::uniform_real_distribution<double> uniform(0.0, 1.0);
                    (void) uniform(functions.rng);

                    start = functions.sample_preferred(
                        *preferred, bounds
                    );
                    } else {
                        const auto category = firstModel.select(
                            functions.rng, person, week, tour, day
                        );

                        start = firstTourStartHistograms[category].sample(
                            functions.rng, bounds.min, bounds.max
                        );
                    }

                assert(bounds.contains(start));

                functions.assign_tour_start(
                    week, tour,
                    static_cast<int>(day.index) * 1440 + start
                );
            }

            // Pass 2: Second tour of each day.
            // Kotlin explicitly disables preference for this pass.
            for (auto& day : week.days) {
                if (day.tours.size() < 2)
                    continue;

                auto& tour = day.tours[1];

                const auto bounds = functions.start_bounds(
                    person, household, routine, budgets,
                    week, day, tour
                );

                if (bounds.empty())
                    throw std::logic_error("No feasible second tour start");

                const auto category = secondModel.select(
                    functions.rng, person, tour, day
                );

                const int start = secondTourstartHistograms[category].sample(
                    functions.rng, bounds.min, bounds.max
                );

                assert(bounds.contains(start));

                functions.assign_tour_start(
                    week, tour,
                    static_cast<int>(day.index) * 1440 + start
                );
            }

            // Pass 3: All remaining tours.
            for (auto& day : week.days) {
                for (std::size_t t = 2; t < day.tours.size(); ++t) {
                    auto& tour = day.tours[t];

                    const auto bounds = functions.start_bounds(
                        person, household, routine, budgets,
                        week, day, tour
                    );

                    if (bounds.empty()) {
                        throw std::logic_error(
                            "No feasible remaining tour start"
                        );
                    }

                    const auto category = otherModel.select(
                        functions.rng, person, week, tour, day
                    );

                    const int start = otherTourstartHistograms[category].sample(
                        functions.rng, bounds.min, bounds.max
                    );

                    assert(bounds.contains(start));

                    functions.assign_tour_start(
                        week, tour,
                        static_cast<int>(day.index) * 1440 + start
                    );
                }
            }
        }
    };
}// namespace mobility
