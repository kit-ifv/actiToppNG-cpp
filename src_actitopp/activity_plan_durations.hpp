//
// Created by fi7528 on 12.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
#include <optional>

#include "activity_plan.hpp"
#include "activity_plan_budgets.hpp"
#include "week_routine.hpp"
#include "execution/duration_calculator.hpp"

namespace mobility {
    struct DurationBounds {
        int min;
        int max;

        [[nodiscard]]
        bool contains(int duration) const noexcept {
            return duration >= min && duration <= max;
        }

        [[nodiscard]]
        bool empty() const noexcept {
            return min > max;
        }
    };

    struct StickyDurationState {
        // Separate state per activity type.
        std::array<std::optional<int>, 6> previous{};

        template<class Calculator>
        int select(
            ActivityType type,
            DurationBounds bounds,
            bool eligible,
            Calculator &calculator
        ) {
            const auto index = static_cast<std::size_t>(type);
            auto &cached = previous[index];

            // Reuse the previous eligible duration with probability 1/3.
            if (eligible && cached && bounds.contains(*cached) &&
                calculator.reuse_previous()) {
                return *cached;
            }

            const int selected = calculator.sample(bounds);

            // Only eligible selections influence future sticky choices.
            if (eligible)
                cached = selected;

            return selected;
        }
    };
inline void assign_main_duration(
    const Person& person,
    const Household& household,
    const WeekRoutine& routine,
    DurationCalculator& functions,
    const TimeBudgets& budgets,
    MobilityWeek& week,
    std::size_t day,
    Index tourIndex,
    bool lead,
    StickyDurationState& state
) {
    static const auto leadModel =
        make_logit_choice_model(LeadActivityDurationUtility{});
    static const auto majorModel =
        make_logit_choice_model(MajorActivityDurationUtility{});

    const Index activityIndex = week.tours[tourIndex].main_activity;
    auto& activity = week.activities[activityIndex];

    const auto bounds = functions.bounds(
        person, household, routine, budgets,
        week, day, tourIndex, activityIndex
    );

    if (bounds.empty()) {
        activity.duration = 1;
        return;
    }

    const auto type = activity.type;
    const bool fixedType =
        type == ActivityType::WORK ||
        type == ActivityType::EDUCATION;

    const bool eligible =
        fixedType &&
        functions.use_standard_duration(
            person, routine, week,
            day, tourIndex, activityIndex, budgets
        ) &&
        functions.budget_fits(
            budgets, week, day, tourIndex, activityIndex, bounds
        );

    auto& cached = state.previous[static_cast<std::size_t>(type)];

    int duration;

    if (eligible && cached && bounds.contains(*cached) &&
        functions.reuse_previous()) {
        duration = *cached;
    } else {
        if (lead) {
            const auto category = leadModel.select(
                functions.rng, person, week,
                day, tourIndex, activityIndex, budgets
            );

            duration = leadActivityDurationHistograms[category]
            .sample(functions.rng, bounds.min, bounds.max);
        } else {
            const auto category = majorModel.select(
                functions.rng, person, week,
                day, tourIndex, activityIndex, budgets
            );

            duration = majorActivityDurationHistograms[category]
            .sample(functions.rng, bounds.min, bounds.max);
        }

        if (eligible)
            cached = duration;
    }

    assert(bounds.contains(duration));
    activity.duration = static_cast<std::uint16_t>(duration);
}
    inline void generate_durations(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        DurationCalculator &functions,
        const TimeBudgets &budgets,
        MobilityWeek &week
    ) {
        static const auto minorModel =
                make_logit_choice_model(MinorActivityDurationUtility{});

        StickyDurationState leadState;
        StickyDurationState majorState;

        // Pass 1: Lead activities
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = week.days[d];
            if (!day.mobile()) continue;

            assign_main_duration(
                person, household, routine, functions, budgets,
                week, d, day.tours.begin, true, leadState
            );
        }

        // Pass 2: Other main activities
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = week.days[d];

            for (Index t = day.tours.begin + (day.mobile() ? 1 : 0);
                 t < day.tours.end; ++t) {
                assign_main_duration(
                    person, household, routine, functions, budgets,
                    week, d, t, false, majorState
                );
            }
        }

        // Pass 3: Minor activities
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = week.days[d];

            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto &tour = week.tours[t];

                for (Index a = tour.activities.begin;
                     a < tour.activities.end; ++a) {
                    if (a == tour.main_activity) continue;

                    auto &activity = week.activities[a];

                    const auto bounds = functions.bounds(
                        person, household, routine, budgets,
                        week, d, t, a
                    );

                    if (bounds.empty()) {
                        activity.duration = 1;
                        continue;
                    }

                    const auto category = minorModel.select(
                        functions.rng, week, d, t, a, budgets
                    );

                    const int duration =
                            minorActivityDurationHistograms[category]
                    .sample(functions.rng, bounds.min, bounds.max);

                    assert(bounds.contains(duration));

                    activity.duration =
                            static_cast<std::uint16_t>(duration);
                }
            }
        }
    }
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
