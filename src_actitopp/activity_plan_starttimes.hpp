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

    template<std::uniform_random_bit_generator RNG>
    struct StartTimeCalculator {
        RNG &rng;

        explicit StartTimeCalculator(RNG &rng) : rng(rng) {
        }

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

        [[nodiscard]]
        static int lower_start_bound(
            const MobilityWeek &week,
            const DayView &day,
            const TourView &tour
        ) {
            const int dayStart = static_cast<int>(day.index) * 1440;

            const auto first = static_cast<std::size_t>(
                tour.activities.data() - week.activities.data()
            );

            int required = week.tripDurations[first - 1];

            // Walk backward until an activity with a fixed start is found.
            for (std::size_t i = first; i-- > 0;) {
                const auto &activity = week.activities[i];

                if (activity.hasStart())
                    return activity.start + activity.duration + required;

                required += activity.duration;

                if (i > 0)
                    required += week.tripDurations[i - 1];
            }

            return dayStart + required;
        }

        /*
         * The lastest start time for a tour, so that the day, under consideration of all trips and activities, can
         * still be completed before the day end.
         */
        [[nodiscard]]
        static int upper_start_bound(
            const MobilityWeek &week,
            const DayView &day,
            const TourView &tour,
            bool disregardDayEnd = false
        ) {
            const int dayEnd = static_cast<int>(day.index) * 1440
                               + 1440 + (disregardDayEnd ? 180 : 0);

            const auto first = static_cast<std::size_t>(
                tour.activities.data() - week.activities.data()
            );

            const auto dayEndIndex = static_cast<std::size_t>(
                day.activities.data() + day.activities.size()
                - week.activities.data()
            );

            const int required = week.requiredDuration(first, dayEndIndex);
            return dayEnd - required;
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
            const TourView &tour,
            bool disregardDayEnd = false
        ) const {
            const int dayStart = static_cast<int>(day.index) * 1440;
            int lower = lower_start_bound(week, day, tour) - dayStart;

            int upper = upper_start_bound(week, day, tour, disregardDayEnd) - dayStart;
            if (lower > upper) {
                lower = lower_start_bound(week, day, tour) - dayStart;
            }
            assert(lower <= upper);

            return {
                lower,
                upper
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
            const Person &person,
            const Household &household,
            const WeekRoutine &routine,
            StartTimeCalculator &functions,
            const TimeBudgets &budgets,
            MobilityWeek &week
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
            const bool hasRelevantMainActivity = std::ranges::any_of(
                week.tours,
                [](const TourView &tour) {
                    const auto type = tour.mainActivity().type;
                    return type == ActivityType::WORK ||
                           type == ActivityType::EDUCATION;
                }
            );

            const bool hasPreferred =
                (person.isAnywayEmployed() || person.isInEducation()) &&
                hasRelevantMainActivity
                    ? hasPreferredModel.select(functions.rng, person, household, week) == 1
                    : false;

            if (hasPreferred) {
                preferred = functions.preferred_tour_start(
                    person, household, routine, budgets, week
                );
            }

            // Pass 1: First tour of each mobile day.
            for (auto &day: week.days) {
                if (!day.mobile())
                    continue;

                auto &tour = day.tours.front();

                const auto bounds = functions.start_bounds(
                    person, household, routine, budgets,
                    week, day, tour
                );

                if (bounds.empty())
                    throw std::logic_error("No feasible first tour start");

                bool usePreferred = false;

                if (preferred) {
                    const auto type = tour.purpose();

                    bool preference_applicable = functions.preference_applicable(person, routine);
                    if ((type == ActivityType::WORK ||
                         type == ActivityType::EDUCATION) &&
                        preference_applicable) {
                        usePreferred = usePreferredModel.select(
                                           functions.rng, person, week,
                                           preferred->histogramStart, tour, day
                                       ) == 1;
                    }
                }

                int start;

                if (usePreferred &&
                    functions.preferred_intersects(*preferred, bounds)
                    ) {
                    // Kotlin consumes one random draw even though no
                    // histogram choice is necessary.
                    std::uniform_real_distribution<double> uniform(0.0, 1.0);
                    (void) uniform(functions.rng);

                    start = functions.sample_preferred(
                        *preferred, bounds
                    );
                } else {
                    const auto &histograms = firstTourStartHistograms;

                    const auto from = histograms.lower_bound(bounds.min);
                    const auto to = histograms.upper_bound(bounds.max);

                    if (from > to) {
                        throw std::logic_error("No feasible first tour histogram");
                    }
                    if (from == to) {
                        // Emergency behaviour does not match
                        start = std::uniform_int_distribution<int>(
                            bounds.min, bounds.max
                        )(functions.rng);
                        // start = histograms[from].sample(functions.rng, bounds.min, bounds.max);
                    } else {
                        const auto category = firstModel.select(
                            functions.rng,
                            from, to + 1,
                            person, week, tour, day
                        );

                        start = histograms[category].sample(
                            functions.rng, bounds.min, bounds.max
                        );
                    }
                }

                assert(bounds.contains(start));

                int absolute_start = static_cast<int>(day.index) * 1440 + start;
                functions.assign_tour_start(
                    week, tour,
                    absolute_start
                );
            }

            // Pass 2: Second tour of each day.
            // Kotlin explicitly disables preference for this pass.
            for (auto &day: week.days) {
                if (day.tours.size() < 2)
                    continue;

                auto &tour = day.tours[1];

                const auto bounds = functions.start_bounds(
                    person, household, routine, budgets,
                    week, day, tour
                );

                if (bounds.empty())
                    throw std::logic_error("No feasible second tour start");

                const auto &histograms = secondTourStartHistograms;

                const auto from = histograms.lower_bound(bounds.min);
                const auto to = histograms.upper_bound(bounds.max);

                if (from > to)
                    throw std::logic_error("No feasible second tour histogram");
                const auto category = (from == to)
                                          ? from
                                          : secondModel.select(
                                              functions.rng, from, to + 1,
                                              person, tour, day
                                          );

                const int start = histograms[category].sample(
                    functions.rng, bounds.min, bounds.max
                );

                assert(bounds.contains(start));

                functions.assign_tour_start(
                    week, tour,
                    static_cast<int>(day.index) * 1440 + start
                );
            }

            // Pass 3: All remaining tours.
            for (auto &day: week.days) {
                for (std::size_t t = 2; t < day.tours.size(); ++t) {
                    auto &tour = day.tours[t];

                    const auto bounds = functions.start_bounds(
                        person, household, routine, budgets,
                        week, day, tour
                    );
                    const int relativeMin = 0;
                    const auto offset = bounds.min;
                    const int relativeMax = bounds.max - offset;
                    if (bounds.empty()) {
                        throw std::logic_error(
                            "No feasible remaining tour start"
                        );
                    }

                    const auto &histograms = otherTourStartHistograms;

                    const auto from = histograms.lower_bound(relativeMin);
                    const auto to = histograms.upper_bound(relativeMax);

                    if (relativeMax < relativeMin) {
                        throw std::logic_error(
                            "No feasible remaining tour histogram"
                        );
                    }

                    const auto category = (from == to)
                                              ? from
                                              : otherModel.select(
                                                  functions.rng, from, to + 1,
                                                  person, week, tour, day
                                              );

                    const int start = histograms[category].sample(
                        functions.rng, relativeMin, relativeMax
                    );


                    const int absoluteStart =
                            static_cast<int>(day.index) * 1440 + offset + start;
                    functions.assign_tour_start(
                        week, tour,
                        absoluteStart
                    );
                }
            }
        }
    };
} // namespace mobility
