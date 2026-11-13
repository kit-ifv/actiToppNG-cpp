//
// Created by fi7528 on 12.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_BUDGETS_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_BUDGETS_HPP
#include "activity_plan.hpp"
#include "enums/AgeCategory.hpp"
#include "choice_config.hpp"

namespace mobility {
    struct TimeBudgets {
        int workBudget = -1;
        int educationBudget = -1;
        int leisureBudget = -1;
        int shoppingBudget = -1;
        int transportBudget = -1;
        int workCategory = -1;
        int educationCategory = -1;
        int leisureCategory = -1;
        int shoppingCategory = -1;
        int transportCategory = -1;


        [[nodiscard]]
        int getCategory(ActivityType type) const noexcept {
            switch (type) {
                case ActivityType::WORK: return workCategory;
                case ActivityType::EDUCATION: return educationCategory;
                case ActivityType::LEISURE: return leisureCategory;
                case ActivityType::SHOPPING: return shoppingCategory;
                case ActivityType::TRANSPORT: return transportCategory;
                default:
                    assert(false && "Unsupported activity type");
                    return -1;
            }
        }

        [[nodiscard]]
        std::size_t getCategoryIndex(ActivityType type) const noexcept {
            const int category = getCategory(type);
            assert(category >= 1 && category <= 5);
            return static_cast<std::size_t>(category - 1);
        }

        [[nodiscard]]
        int getBudget(ActivityType type) const noexcept {
            switch (type) {
                case ActivityType::WORK: return workBudget;
                case ActivityType::EDUCATION: return educationBudget;
                case ActivityType::LEISURE: return leisureBudget;
                case ActivityType::SHOPPING: return shoppingBudget;
                case ActivityType::TRANSPORT: return transportBudget;
                default:
                    assert(false && "Unsupported activity type");
                    return -1;
            }
        }

        [[nodiscard]]
        std::size_t averageTimeCategory(
            ActivityType type,
            std::size_t day,
            const ActivityTracker &tracker
        ) const noexcept {
            const int count = tracker.countActivities(day, type);
            assert(count > 0);

            const int minutes = std::clamp(getBudget(type) / count, 1, 1440);

            if (minutes <= 14) return 0;
            if (minutes <= 29) return 1;
            if (minutes <= 59) return 2;
            if (minutes <= 119) return 3;
            return 4; // OTHER
        }
    };

    struct BudgetFunctions {
        fastchoice::HistogramConfig config;

        [[nodiscard]] fastchoice::BudgetSelection pick(
            ActivityType type,
            const Person &person,
            const Household &household,
            const WeekRoutine &routine,
            const MobilityWeek &week
        ) const;
    };

    template<class BudgetFunctions>
    [[nodiscard]] TimeBudgets generate_time_budgets(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        const MobilityWeek &mobility_week,
        const BudgetFunctions &functions
    ) {
        const auto &tracker = mobility_week.tracker;

        // The adapter selects a histogram through the utility model,
        // then samples it using the configured histogram method.
        const auto select = [&](ActivityType type) -> fastchoice::BudgetSelection {
            if (tracker.countDays(type) == 0)
                return {}; // NO_TIME

            return functions.pick(
                type,
                person,
                household,
                routine,
                mobility_week
            );
        };

        const auto work = select(ActivityType::WORK);
        const auto education = select(ActivityType::EDUCATION);
        const auto leisure = select(ActivityType::LEISURE);
        const auto shopping = select(ActivityType::SHOPPING);
        const auto transport = select(ActivityType::TRANSPORT);

        return TimeBudgets{
            .workBudget = work.minutes,
            .educationBudget = education.minutes,
            .leisureBudget = leisure.minutes,
            .shoppingBudget = shopping.minutes,
            .transportBudget = transport.minutes,
            .workCategory = work.category,
            .educationCategory = education.category,
            .leisureCategory = leisure.category,
            .shoppingCategory = shopping.category,
            .transportCategory = transport.category
        };
    }
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_BUDGETS_HPP
