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
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        DurationCalculator &functions,
        const TimeBudgets &budgets,
        const MobilityWeek &week,
        const DayView &day,
        TourView &tour,
        bool lead,
        StickyDurationState &state
    ) {
        static const auto leadModel =
                make_logit_choice_model(LeadActivityDurationUtility{});

        static const auto majorModel =
                make_logit_choice_model(MajorActivityDurationUtility{});

        auto &activity = tour.mainActivity();
        const auto bounds = functions.bounds(
            person, household, routine, budgets,
            week, day, tour, activity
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
                    person, week,
                    budgets, activity, tour, day
                ) &&
                functions.budget_fits(
                    budgets, week,
                    day, tour, activity, bounds
                );

        auto &cached = state.previous[static_cast<std::size_t>(type)];

        int duration;

        if (eligible && cached && bounds.contains(*cached) &&
            functions.reuse_previous()) {
            duration = *cached;
        } else {
            if (lead) {
                const auto category = leadModel.select(
                    functions.rng,
                    person, week,
                    budgets, activity, tour, day
                );

                duration = leadActivityDurationHistograms[category]
                        .sample(functions.rng, bounds.min, bounds.max);
            } else {
                const auto category = majorModel.select(
                    functions.rng,
                    person, week,
                    budgets, activity, tour, day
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
        const bool result = std::ranges::none_of(week.activities, [](const Activity& item) {
           return item.type == ActivityType::UNASSIGNED;
        });
        assert(result);
        // Pass 1: Lead activities
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = week.days[d];
            if (!day.mobile()) continue;

            assign_main_duration(
                person, household, routine, functions, budgets,
                week, day, day.mainTour(), true, leadState
            );
        }

        // Pass 2: Other main activities
        for (auto& day : week.days) {
            // Skip the first tour, which was handled in the lead pass.
            for (std::size_t t = 1; t < day.tours.size(); ++t) {
                assign_main_duration(
                    person, household, routine, functions, budgets,
                    week, day, day.tours[t], false, majorState
                );
            }
        }

        // Pass 3: Minor activities
        for (auto& day : week.days) {
            for (auto& tour : day.tours) {
                for (auto& activity : tour.activities) {
                    if (&activity == &tour.mainActivity())
                        continue;

                    const auto bounds = functions.bounds(
                        person, household, routine, budgets,
                        week, day, tour, activity
                    );

                    if (bounds.empty()) {
                        activity.duration = 1;
                        continue;
                    }

                    const auto category = minorModel.select(
                        functions.rng,
                        week, budgets, activity, tour, day
                    );

                    const int duration =
                        minorActivityDurationHistograms[category].sample(
                            functions.rng, bounds.min, bounds.max
                        );

                    assert(bounds.contains(duration));

                    activity.duration = static_cast<std::uint16_t>(duration);
                }
            }
        }
    }
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
