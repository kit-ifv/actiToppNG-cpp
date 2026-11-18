#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

#include "activityduration/first_activity_standardduration.hpp"
#include "activityduration/lead_activity_duration.hpp"
#include "activityduration/major_activity_duration.hpp"
#include "activityduration/minor_activity_duration.hpp"
#include "histogram_sources/leadActivityDurationHistograms.hpp"
#include "histogram_sources/majorActivityDurationHistograms.hpp"
#include "histogram_sources/minorActivityDurationHistograms.hpp"


namespace mobility {
    template<std::uniform_random_bit_generator RNG>
    struct DurationCalculator {
        RNG &rng;

        explicit DurationCalculator(RNG &rng) : rng(rng) {
        }

        struct DurationBounds {
            int min;
            int max;

            constexpr bool empty() const noexcept {
                return min > max;
            }

            constexpr bool contains(int duration) const noexcept {
                return duration >= min && duration <= max;
            }
        };

        // 1. Feasible duration bounds.
        // Delegates to the existing duration constraints.
        DurationBounds bounds(
            const Person &person,
            const Household &household,
            const WeekRoutine &routine,
            const TimeBudgets &budgets,
            const MobilityWeek &week,
            const DayView &day,
            const TourView &tour,
            const Activity &activity
        ) const {

            return {
                1,
                static_cast<int>(activity.duration) + day.unassigned_minutes
            };
        }

        bool budget_fits(
            const TimeBudgets &budgets,
            const MobilityWeek &week,
            const DayView &day,
            const TourView &tour,
            const Activity &activity,
            const DurationBounds &bounds
        ) const {
            const auto type = activity.type;
            const auto count = week.tracker.countActivities(day.index, type);

            if (count == 0)
                return false;

            const int average = budgets.getBudget(type) / count;
            return bounds.contains(average);
        }

        // 2. Kotlin: firstActivityUsesStandardDuration
        bool use_standard_duration(
            const Person &person,
            const MobilityWeek &week,
            const TimeBudgets &budgets,
            const Activity &activity,
            const TourView &tour,
            const DayView &day
        ) {
            static const auto model =
                    make_logit_choice_model(ActivityStandardDurationUtility{});

            const auto choice = model.select(
                rng, person, week, budgets,
                activity, tour, day
            );

            return choice == 1;
        }


        // Kotlin sticky selector: previous duration reuse probability.
        bool reuse_previous() {
            return std::uniform_int_distribution<int>(0, 2)(rng) == 0;
        }

        // 4. Lead activity duration histogram selection.
        template<class Bounds>
        int sample_lead(
            ActivityType type,
            const Bounds &bounds,
            const Person &person,
            const WeekRoutine &routine,
            const MobilityWeek &week,
            std::size_t dayIndex,
            const TimeBudgets &budgets,
            const Activity &activity,
            const TourView &tour,
            const DayView &day
        ) {
            static const auto model =
                    make_logit_choice_model(LeadActivityDurationUtility{});

            const auto category = model.select(
                rng, person, week, budgets,
                activity, tour, day
            );

            return leadActivityDurationHistograms[category].sample(rng, bounds);
        }

        // 5. Major activity duration histogram selection.
        template<class Bounds>
        int sample_major(
            ActivityType type,
            const Bounds &bounds,
            const Person &person,
            const WeekRoutine &routine,
            const MobilityWeek &week,
            std::size_t dayIndex,
            const TimeBudgets &budgets,
            const Activity &activity,
            const TourView &tour,
            const DayView &day
        ) {
            static const auto model =
                    make_logit_choice_model(MajorActivityDurationUtility{});

            const auto category = model.select(
                rng, person, week, budgets,
                activity, tour, day
            );

            return majorActivityDurationHistograms[category].sample(rng, bounds);
        }

        // 6. Minor activity duration histogram selection.
        template<class Bounds>
        int sample_minor(
            ActivityType type,
            const Bounds &bounds,
            const Person &person,
            const WeekRoutine &routine,
            const MobilityWeek &week,
            std::size_t dayIndex,
            const TimeBudgets &budgets,
            const Activity &activity,
            const TourView &tour,
            const DayView &day
        ) {
            static const auto model =
                    make_logit_choice_model(MinorActivityDurationUtility{});

            const auto category = model.select(
                rng, week, budgets,
                activity, tour, day
            );

            return minorActivityDurationHistograms[category].sample(
                rng, bounds.min, bounds.max
            );
        }
    };
} // namespace mobility
