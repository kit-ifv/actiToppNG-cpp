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

    struct StickyHistogram {
        std::vector<int> history;

        template<class RNG, class Histogram>
        int sample(RNG &rng, const Histogram &histogram, int min, int max) {
            double r = std::uniform_real_distribution<double>(0.0, 1.0)(rng);

            for (int previous: history) {
                if (r < 1.0 / 3.0) {
                    if (previous >= min && previous <= max)
                        return record(previous);
                    break;
                }
                r = (r - 1.0 / 3.0) * 1.5; // TODO What is this line doing
            }

            return record(histogram.sample(rng, min, max));
        }

    private:
        int record(int duration) {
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

    template<class RNG, class Utility, class Table>
    int select_sticky_duration(
        RNG &rng,
        const Utility &utility,
        const Table &table,
        StickyDurationState &state,
        ActivityType type,
        int targetMinutes,
        int min,
        int max,
        const Person &person,
        const MobilityWeek &week,
        const TimeBudgets &budgets,
        const Activity &activity,
        const TourView &tour,
        const DayView &day
    ) {
        std::vector<float> utilities(table.size());

        utility.utilities(
            utilities.data(),
            person, week, budgets, activity, tour, day
        );

        const auto middle = table.upper_bound(targetMinutes);
        const auto first = middle > 0 ? middle - 1 : middle;
        const auto last = std::min(middle + 1, table.size() - 1);

        std::array<std::size_t, 3> candidates{};
        std::array<double, 3> weights{};
        std::size_t count = 0;

        for (std::size_t i = first; i <= last; ++i) {
            const auto begin = i == 0 ? 0 : table.ends[i - 1];
            const auto end = table.ends[i];

            // Exclude histograms with no supported values inside the bounds.
            if (table.storage.elements[begin] > max ||
                table.storage.elements[end - 1] < min)
                continue;

            candidates[count] = i;
            weights[count] = i == middle
                                 ? 1.1 * utilities[i]
                                 : utilities[i];
            ++count;
        }

        if (count == 0)
            throw std::logic_error("No feasible sticky duration histogram");

        // Stable softmax across at most three alternatives.
        const double maximum = *std::max_element(
            weights.begin(), weights.begin() + count
        );

        for (std::size_t i = 0; i < count; ++i)
            weights[i] = std::exp(weights[i] - maximum);

        const auto selected = std::discrete_distribution<std::size_t>(
            weights.begin(), weights.begin() + count
        )(rng);

        const auto category = candidates[selected];

        return state.get(type, category).sample(
            rng, table[category], min, max
        );
    }

    template<class Calculator, class StickyState>
    inline void assign_main_duration(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        Calculator &functions,
        const TimeBudgets &budgets,
        const MobilityWeek &week,
        DayView &day,
        TourView &tour,
        bool lead,
        StickyState &state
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
            day.assignDuration(activity, 1);
            return;
        }

        const bool fixedType =
                activity.type == ActivityType::WORK ||
                activity.type == ActivityType::EDUCATION;

        const bool eligible =
                fixedType &&
                functions.use_standard_duration(
                    person, week, budgets, activity, tour, day
                ) &&
                functions.budget_fits(
                    budgets, week, day, tour, activity, bounds
                );

        int duration;

        if (eligible) {
            const int targetMinutes = budgets.averageTimePerDay(activity.type, day.index, week.tracker);
            /* dayPlan.getBudget(activity.type) equivalent */
            ;

            if (lead) {
                duration = select_sticky_duration(
                    functions.rng,
                    LeadActivityDurationUtility{},
                    leadActivityDurationHistograms,
                    state,
                    activity.type, targetMinutes,
                    bounds.min, bounds.max,
                    person, week, budgets, activity, tour, day
                );
            } else {
                duration = select_sticky_duration(
                    functions.rng,
                    MajorActivityDurationUtility{},
                    majorActivityDurationHistograms,
                    state,
                    activity.type, targetMinutes,
                    bounds.min, bounds.max,
                    person, week, budgets, activity, tour, day
                );
            }
        } else if (lead) {
            const auto &histograms = leadActivityDurationHistograms;

            const auto from = histograms.lower_bound(bounds.min);
            const auto to = histograms.upper_bound(bounds.max);

            if (from == to) {
                duration = histograms[from].sample(
                    functions.rng, bounds.min, bounds.max
                );
            } else {
                const auto category = leadModel.select(
                    functions.rng, from, to,
                    person, week, budgets, activity, tour, day
                );

                duration = histograms[category].sample(
                    functions.rng, bounds.min, bounds.max
                );
            }
        } else {
            const auto &histograms = majorActivityDurationHistograms;

            const auto from = histograms.lower_bound(bounds.min);
            const auto to = histograms.upper_bound(bounds.max);

            if (from == to) {
                duration = histograms[from].sample(
                    functions.rng, bounds.min, bounds.max
                );
            } else {
                const auto category = majorModel.select(
                    functions.rng, from, to,
                    person, week, budgets, activity, tour, day
                );

                duration = histograms[category].sample(
                    functions.rng, bounds.min, bounds.max
                );
            }
        }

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
                                                  0, to,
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
