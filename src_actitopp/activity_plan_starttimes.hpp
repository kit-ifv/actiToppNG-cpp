//
// Created by fi7528 on 12.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_STARTTIMES_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_STARTTIMES_HPP
#include <optional>

#include "activity_plan_budgets.hpp"
#include "week_routine.hpp"

namespace mobility {
template<class StartTimeCalculator>
void generate_start_times(
    const Person& person,
    const Household& household,
    const WeekRoutine& routine,
    StartTimeCalculator& functions,
    const TimeBudgets& budgets,
    MobilityWeek& mobility_week
) {
    // One preferred histogram for the entire person/week.
    // nullopt means no applicable preference.
    const auto preferred = functions.preferred_tour_start(
        person, household, routine, budgets, mobility_week
    );

    // Assign a start to a specific tour.
    // The calculator handles feasibility bounds and travel times.
    const auto assign = [&](std::size_t d, Index t, int position) {
        const auto& day = mobility_week.days[d];

        // Bounds depend on previously assigned start times.
        const auto bounds = functions.start_bounds(
            person, household, routine, budgets,
            mobility_week, d, t
        );

        if (bounds.empty()) {
            throw std::logic_error("No feasible tour start time");
        }

        int relativeStart;

        switch (position) {
            case 0: {
                // First tour: preference can influence selection.
                const bool usePreferred =
                    preferred.has_value() &&
                    functions.use_preferred_start(
                        person, routine, mobility_week,
                        d, t, *preferred
                    );

                relativeStart = functions.sample_first_start(
                    d, t, bounds,
                    usePreferred ? preferred : std::nullopt,
                    mobility_week
                );
                break;
            }

            case 1:
                // Second tour: preference explicitly disabled.
                relativeStart = functions.sample_second_start(
                    d, t, bounds, mobility_week
                );
                break;

            default:
                // Remaining tours: relative histogram sampling.
                relativeStart = functions.sample_relative_start(
                    d, t, bounds, mobility_week
                );
                break;
        }

        assert(bounds.contains(relativeStart));

        // Convert day-relative minutes to absolute week minutes.
        const int absoluteStart =
            static_cast<int>(d) * 1440 + relativeStart;

        // Assign tour start and propagate activity/travel timing.
        functions.assign_tour_start(
            mobility_week, d, t, absoluteStart
        );
    };

    // Pass 1: first tour of every mobile day.
    for (std::size_t d = 0; d < 7; ++d) {
        const auto& day = mobility_week.days[d];
        if (day.mobile()) {
            assign(d, day.tours.begin, 0);
        }
    }

    // Pass 2: second tour of every day, if present.
    for (std::size_t d = 0; d < 7; ++d) {
        const auto& day = mobility_week.days[d];

        if (day.tours.size() >= 2) {
            assign(d, day.tours.begin + 1, 1);
        }
    }

    // Pass 3: all remaining tours.
    for (std::size_t d = 0; d < 7; ++d) {
        const auto& day = mobility_week.days[d];

        for (Index t = day.tours.begin + 2;
             t < day.tours.end; ++t) {
            assign(d, t, 2);
        }
    }
}
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_STARTTIMES_HPP
