//
// Created by fi7528 on 12.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
#include <optional>

#include "activity_plan.hpp"
#include "activity_plan_budgets.hpp"
#include "week_routine.hpp"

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

    template<class DurationCalculator>
    void generate_durations(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        DurationCalculator &functions,
        const TimeBudgets &budgets,
        MobilityWeek &mobility_week
    ) {
        StickyDurationState leadState;
        StickyDurationState majorState;

        auto assignMain = [&](std::size_t d, Index t, bool first) {
            const auto &tour = mobility_week.tours[t];
            auto &activity = mobility_week.activities[tour.main_activity];

            const auto bounds = functions.bounds(
                person, household, routine, budgets,
                mobility_week, d, t, tour.main_activity
            );

            const auto type = activity.type;

            // Kotlin: standard durations apply to WORK and EDUCATION.
            const bool fixedType =
                    type == ActivityType::WORK ||
                    type == ActivityType::EDUCATION;

            const bool eligible =
                    fixedType &&
                    functions.use_standard_duration(
                        person, routine, mobility_week,
                        d, t, tour.main_activity
                    ) &&
                    functions.budget_fits(
                        budgets, mobility_week, d, t, tour.main_activity,
                        bounds
                    );

            if (bounds.empty()) {
                activity.duration = 1;
                return;
            }

            auto &state = first ? leadState : majorState;

            // Histogram selection differs between lead and major activities.
            auto sampler = [&]() {
                return first
                           ? functions.sample_lead(
                               type, bounds, person, routine, mobility_week, d, t
                           )
                           : functions.sample_major(
                               type, bounds, person, routine, mobility_week, d, t
                           );
            };

            const auto index = static_cast<std::size_t>(type);
            auto &cached = state.previous[index];

            int duration;

            if (eligible && cached && bounds.contains(*cached) &&
                functions.reuse_previous()) {
                duration = *cached;
            } else {
                duration = sampler();
                if (eligible)
                    cached = duration;
            }

            assert(bounds.contains(duration));
            activity.duration = static_cast<std::uint16_t>(duration);
        };

        // Pass 1: first tour's main activity on every mobile day.
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = mobility_week.days[d];
            if (!day.mobile()) continue;

            assignMain(d, day.tours.begin, true);
        }

        // Pass 2: main activities of all remaining tours.
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = mobility_week.days[d];

            for (Index t = day.tours.begin + (day.mobile() ? 1 : 0);
                 t < day.tours.end; ++t) {
                assignMain(d, t, false);
            }
        }

        // Pass 3: all minor activities, chronologically.
        for (std::size_t d = 0; d < 7; ++d) {
            const auto &day = mobility_week.days[d];

            for (Index t = day.tours.begin; t < day.tours.end; ++t) {
                const auto &tour = mobility_week.tours[t];

                for (Index a = tour.activities.begin;
                     a < tour.activities.end; ++a) {
                    if (a == tour.main_activity) continue;

                    const auto bounds = functions.bounds(
                        person, household, routine, budgets,
                        mobility_week, d, t, a
                    );

                    const int duration = bounds.empty()
                                             ? 1
                                             : functions.sample_minor(
                                                 mobility_week.activities[a].type,
                                                 bounds, person, routine, mobility_week, d, t, a
                                             );

                    assert(bounds.empty() || bounds.contains(duration));

                    mobility_week.activities[a].duration =
                            static_cast<std::uint16_t>(duration);
                }
            }
        }
    }
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
