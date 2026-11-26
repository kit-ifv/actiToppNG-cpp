//
// Created by fi7528 on 12.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
#include <iostream>
#include <optional>
#include <ostream>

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

    struct StickyHistogram {
        std::vector<int> history;

        template<class RNG, class Histogram>
        int sample(
            RNG& rng,
            const Histogram& histogram,
            int min,
            int max
        ) const {
            double r = std::uniform_real_distribution<double>(0.0, 1.0)(rng);

            for (auto it = history.rbegin(); it != history.rend(); ++it) {
                if (r < 1.0 / 3.0) {
                    if (*it >= min && *it <= max)
                        return *it;
                    break;
                }

                r = (r - 1.0 / 3.0) * 1.5;
            }

            return histogram.sample(rng, min, max);
        }

        template<class RNG, class Histogram>
        int sampleAndRecord(
            RNG& rng,
            const Histogram& histogram,
            int min,
            int max
        ) {
            const int duration = sample(rng, histogram, min, max);
            history.push_back(duration);
            return duration;
        }
    };

    struct StickyDurationState {
        std::array<std::vector<StickyHistogram>, ActivityTracker::TYPE_COUNT> byType;

        template<class Table>
        explicit StickyDurationState(const Table &table) {
            for (auto &histograms: byType)
                histograms.resize(table.size());
        }

        StickyHistogram &get(ActivityType type, std::size_t category) {
            return byType[static_cast<std::size_t>(type)][category];
        }
        void reset() noexcept {
            for (auto& histories : byType)
                for (auto& histogram : histories)
                    histogram.history.clear();
        }
    };

    template<class RNG, class Model, class Table>
    int select_sticky_duration(
        RNG& rng,
        const Model& model,
        const Table& table,
        StickyDurationState& state,
        ActivityType type,
        int targetMinutes,
        int min,
        int max,
        const Person& person,
        const MobilityWeek& week,
        const TimeBudgets& budgets,
        const Activity& activity,
        const TourView& tour,
        const DayView& day
    ) {
        const auto middle = table.upper_bound(targetMinutes);

        auto first = middle > 0 ? middle - 1 : middle;
        auto last = std::min(middle + 1, table.size() - 1);

        // Exclude neighboring histograms outside the feasible bounds.
        while (first < middle &&
               table.storage.elements[table.ends[first] - 1] < min) {
            ++first;
               }

        while (last > middle) {
            const auto begin = last == 0 ? 0 : table.ends[last - 1];

            if (table.storage.elements[begin] <= max)
                break;

            --last;
        }

        // ChoiceModel uses an exclusive upper bound.
        const auto category = model.selectModified(
            rng,
            first,
            last + 1,
            [middle](std::size_t i, float utility) {
                return i == middle ? 1.1f * utility : utility;
            },
            person, week, budgets, activity, tour, day
        );

        return state.get(type, category).sampleAndRecord(
            rng, table[category], min, max
        );
    }
    template<class RNG, class Model, class Table, class StickyState, class... Args>
    int select_main_duration(
        RNG& rng,
        const Model& model,
        const Table& histograms,
        StickyState& state,
        bool sticky,
        ActivityType type,
        int targetMinutes,
        int min,
        int max,
        const Args&... args
    ) {
        if (sticky) {
            return select_sticky_duration(
                rng, model, histograms, state,
                type, targetMinutes, min, max,
                args...
            );
        }

        const auto from = histograms.lower_bound(min);
        const auto to = histograms.upper_bound(max);

        const auto category = from == to
            ? from
            : model.select(rng, from, to + 1, args...);

        return state.get(type, category).sample(
            rng, histograms[category], min, max
        );
    }
    template<class Calculator, class StickyState>
    inline void assign_main_duration(
        const Person& person,
        const Household& household,
        const WeekRoutine& routine,
        Calculator& functions,
        const TimeBudgets& budgets,
        const MobilityWeek& week,
        DayView& day,
        TourView& tour,
        bool lead,
        StickyState& state
    ) {
        static const auto leadModel =
            make_logit_choice_model(LeadActivityDurationUtility{});

        static const auto majorModel =
            make_logit_choice_model(MajorActivityDurationUtility{});

        auto& activity = tour.mainActivity();

        const auto bounds = functions.bounds(
            person, household, routine, budgets,
            week, day, tour, activity
        );

        if (bounds.empty()) {
            day.assignDuration(activity, 1);
            return;
        }

        const bool fixedType =
            activity.type == ActivityType::WORK ||
            activity.type == ActivityType::EDUCATION;

        const bool sticky =
             fixedType &&
            functions.use_standard_duration(
                person, week, budgets, activity, tour, day
            );
            // functions.budget_fits(
            //     budgets, week, day, tour, activity, bounds
            // );
        const int targetMinutes = sticky
            ? budgets.averageTimePerDay(
                activity.type, day.index, week.tracker
            )
            : 0;

        const auto choose = [&](const auto& model, const auto& histograms) {
            return select_main_duration(
                functions.rng,
                model,
                histograms,
                state,
                sticky,
                activity.type,
                targetMinutes,
                bounds.min,
                bounds.max,
                person, week, budgets, activity, tour, day
            );
        };

        const int duration = lead
            ? choose(leadModel, leadActivityDurationHistograms)
            : choose(majorModel, majorActivityDurationHistograms);

        assert(bounds.contains(duration));
        day.assignDuration(activity, duration);
    }

    template<class Calculator>
    inline void generate_durations(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        Calculator &functions,
        const TimeBudgets &budgets,
        MobilityWeek &week
    ) {
        static const auto minorModel =
                make_logit_choice_model(MinorActivityDurationUtility{});

        thread_local StickyDurationState leadState{leadActivityDurationHistograms};
        thread_local StickyDurationState majorState{majorActivityDurationHistograms};
        leadState.reset();
        majorState.reset();
        assert(std::ranges::none_of(week.activities, [](const Activity &item) {
            return item.type == ActivityType::UNASSIGNED;
            }));
        // Pass 1: Lead activities
        for (std::size_t d = 0; d < 7; ++d) {
            auto &day = week.days[d];
            if (!day.mobile()) continue;

            assign_main_duration(
                person, household, routine, functions, budgets,
                week, day, day.tours[0], true, leadState
            );
        }

        // Pass 2: Other main activities
        for (auto &day: week.days) {
            // Skip the first tour, which was handled in the lead pass.
            for (std::size_t t = 1; t < day.tours.size(); ++t) {
                assign_main_duration(
                    person, household, routine, functions, budgets,
                    week, day, day.tours[t], false, majorState
                );
            }
        }

        // Pass 3: Minor activities
        for (auto &day: week.days) {
            for (auto &tour: day.tours) {
                for (auto &activity: tour.activities) {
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
                    const auto to = minorActivityDurationHistograms.upper_bound(bounds.max);

                    const auto category = to == 0
                                              ? 0
                                              : minorModel.select(
                                                  functions.rng,
                                                  0, to + 1,
                                                  week, budgets, activity, tour, day
                                              );

                    const int duration =
                            minorActivityDurationHistograms[category].sample(
                                functions.rng, bounds.min, bounds.max
                            );

                    assert(bounds.contains(duration));
                    day.assignDuration(activity, duration);
                }
            }
        }
    }
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_DURATIONS_HPP
