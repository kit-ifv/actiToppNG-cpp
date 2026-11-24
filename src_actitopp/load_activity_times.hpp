//
// Created by fi7528 on 20.11.2026.
//

#ifndef FASTCHOICEMODEL_LOAD_ACTIVITY_TIMES_HPP
#define FASTCHOICEMODEL_LOAD_ACTIVITY_TIMES_HPP
#include "activity_plan_budgets.hpp"

namespace mobility {
    inline void load_activity_times(
        const Person& person,
        const TimeBudgets& budgets,
        MobilityWeek& week
    ) {
        const auto& tracker = week.tracker;

        auto assign = [&](DayView& day, Activity& activity) {
            day.assignDuration(
                activity,
                budgets.averageTimePerDay(activity.type, day.index, tracker) / 2
            );
        };

        for (auto& day : week.days) {
            int sum = 0;

            for (std::size_t i = 0; i < ActivityTracker::TYPE_COUNT; ++i) {
                if (tracker.activitiesPerDay[day.index][i] > 0)
                    sum += defaultActivityTimes[i];
            }

            assert(1440 - week.tripDurationsOfDay(day) > sum);
        }

        // Pass 1: Main activity of the first tour on each day
        for (auto& day : week.days)
            if (day.mobile())
                assign(day, day.tours[0].mainActivity());

        // Pass 2: Main activities of all remaining tours
        for (auto& day : week.days)
            for (std::size_t t = 1; t < day.tours.size(); ++t)
                assign(day, day.tours[t].mainActivity());

        // Pass 3: Side activities
        for (auto& day : week.days)
            for (auto& tour : day.tours)
                for (auto& activity : tour.activities)
                    if (&activity != &tour.mainActivity())
                        assign(day, activity);
    }
}
#endif //FASTCHOICEMODEL_LOAD_ACTIVITY_TIMES_HPP