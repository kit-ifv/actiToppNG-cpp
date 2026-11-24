//
// Created by fi7528 on 12.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_BUDGETS_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_BUDGETS_HPP
#include "enums/AgeCategory.hpp"
#include "choice_config.hpp"
#include "fastchoice/choice_model.hpp"
#include "histogram_sources/workBudgetHistograms.hpp"
#include "histogram_sources/educationBudgetHistograms.hpp"
#include "histogram_sources/transportBudgetHistograms.hpp"
#include "histogram_sources/leisureBudgetHistograms.hpp"
#include "histogram_sources/shoppingBudgetHistograms.hpp"
#include "timebudgets/educationbudget_utility.hpp"
#include "timebudgets/leisurebudget_utility.hpp"
#include "timebudgets/shoppingbudget_utility.hpp"
#include "timebudgets/transportbudget_utility.hpp"
#include "timebudgets/workbudget_utility.hpp"
#include "activity_plan.hpp"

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

        /*
         * The Category Index is used in utility functions, but only up to some categories,
         */
        [[nodiscard]]
        WeekTimeBudgetCategory getCategoryIndex(const ActivityType type) const noexcept {
            const int category = getCategory(type);

            assert(category >= 1);

            return category <= 5
                ? static_cast<WeekTimeBudgetCategory>(category - 1)
                : WeekTimeBudgetCategory::OTHER;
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
        int averageTimePerDay(
            const ActivityType type,
            const size_t day_index,
            const ActivityTracker & activity_tracker
            ) const {
            if (type == ActivityType::HOME) return 1;
            const auto count =  activity_tracker.countActivities(day_index, type);
            assert(count > 0);
            const int minutes = std::clamp(getBudget(type) / activity_tracker.countDays(type) / count, 1, 1440);
            return minutes;

        }

        [[nodiscard]]
        std::size_t averageTimeCategoryWeighted(
            const ActivityType type,
            const std::size_t day,
            const ActivityTracker &tracker
        ) const noexcept {
            const int minutes = averageTimePerDay(type, day, tracker);

            if (minutes < 1)   return 10; // No matching coefficient
            if (minutes < 15)  return 0;
            if (minutes < 30)  return 1;
            if (minutes < 60)  return 2;
            if (minutes < 480) return minutes / 60 + 2;
            return 10; // No matching coefficient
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

    template<std::uniform_random_bit_generator RNG>
    [[nodiscard]] TimeBudgets generate_time_budgets(
        const Person &person,
        const Household &household,
        const WeekRoutine &routine,
        const MobilityWeek &week,
        RNG& rng
    ) {


        static const auto workModel =
                make_logit_choice_model(WorkTimeBudgetUtility{});
        static const auto educationModel =
                make_logit_choice_model(EducationTimeBudgetUtility{});
        static const auto leisureModel =
                make_logit_choice_model(LeisureTimeBudgetUtility{});
        static const auto shoppingModel =
                make_logit_choice_model(ShoppingTimeBudgetUtility{});
        static const auto transportModel =
                make_logit_choice_model(TransportTimeBudgetUtility{});


        // WORK
        int workMinutes = 0;
        int workCategory = 0;
        if (week.tracker.countDays(ActivityType::WORK) > 0) {
            const auto index = workModel.select(rng, person, week);
            workMinutes = workBudgetHistograms[index].sample(rng);
            workCategory = static_cast<int>(index) + 1;
        }

        // EDUCATION
        int educationMinutes = 0;
        int educationCategory = 0;
        if (week.tracker.countDays(ActivityType::EDUCATION) > 0) {
            const auto index = educationModel.select(rng, person, week);
            educationMinutes = educationBudgetHistograms[index].sample(rng);
            educationCategory = static_cast<int>(index) + 1;
        }

        // LEISURE
        int leisureMinutes = 0;
        int leisureCategory = 0;
        if (week.tracker.countDays(ActivityType::LEISURE) > 0) {
            const auto index = leisureModel.select(rng, person, week);
            leisureMinutes = leisureBudgetHistograms[index].sample(rng);
            leisureCategory = static_cast<int>(index) + 1;
        }

        // SHOPPING
        int shoppingMinutes = 0;
        int shoppingCategory = 0;
        if (week.tracker.countDays(ActivityType::SHOPPING) > 0) {
            const auto index = shoppingModel.select(rng, person, week);
            shoppingMinutes = shoppingBudgetHistograms[index].sample(rng);
            shoppingCategory = static_cast<int>(index) + 1;
        }

        // TRANSPORT
        int transportMinutes = 0;
        int transportCategory = 0;
        if (week.tracker.countDays(ActivityType::TRANSPORT) > 0) {
            const auto index = transportModel.select(rng, person, week);
            transportMinutes = transportBudgetHistograms[index].sample(rng);
            transportCategory = static_cast<int>(index) + 1;
        }

        return TimeBudgets{
            .workBudget = workMinutes,
            .educationBudget = educationMinutes,
            .leisureBudget = leisureMinutes,
            .shoppingBudget = shoppingMinutes,
            .transportBudget = transportMinutes,
            .workCategory = workCategory,
            .educationCategory = educationCategory,
            .leisureCategory = leisureCategory,
            .shoppingCategory = shoppingCategory,
            .transportCategory = transportCategory
        };
    }
}
#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_BUDGETS_HPP
