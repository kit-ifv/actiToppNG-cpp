//
// Created by fi7528 on 18.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_PLAN_ROUTINE_HPP
#define FASTCHOICEMODEL_ACTIVITY_PLAN_ROUTINE_HPP
#include "week_routine.hpp"
#include "fastchoice/choice_model.hpp"
#include "weekroutine/avg_activityamount_utility.hpp"
#include "weekroutine/avg_touramount_utility.hpp"
#include "weekroutine/education_days_utility.hpp"
#include "weekroutine/immobile_days_utility.hpp"
#include "weekroutine/leisure_days_utility.hpp"
#include "weekroutine/service_days_utility.hpp"
#include "weekroutine/shopping_days_utility.hpp"
#include "weekroutine/work_days_utility.hpp"

#endif //FASTCHOICEMODEL_ACTIVITY_PLAN_ROUTINE_HPP


namespace mobility {
    template<std::uniform_random_bit_generator RNG>
    WeekRoutine generate_routine(
        const Person &person,
        const Household &household,
        RNG &rng
    ) {
        WeekRoutine routine{};
        static const auto work_day_model = make_logit_choice_model(WorkingDaysUtility{});
        static const auto education_day_model = make_logit_choice_model(EducationDaysUtility{});
        static const auto leisure_day_model = make_logit_choice_model(LeisureDaysUtility{});
        static const auto shopping_day_model = make_logit_choice_model(ShoppingDaysUtility{});
        static const auto service_day_model = make_logit_choice_model(ServiceDaysUtility{});
        static const auto immobile_day_model = make_logit_choice_model(ImmobileDaysUtility{});
        static const auto avg_touramount_model = make_logit_choice_model(TourAmountUtility{});
        static const auto avg_activityamount_model = make_logit_choice_model(ActivityAmountUtility{});

        routine.amountOfWorkingDays = static_cast<int>(work_day_model.select(rng, person, household));
        routine.amountOfEducationDays = static_cast<int>(education_day_model.select(rng, person, routine));
        routine.amountOfLeisureDays = static_cast<int>(leisure_day_model.select(rng, person, household, routine));
        routine.amountOfShoppingDays = static_cast<int>(shopping_day_model.select(rng, person, household, routine));
        routine.amountOfServiceDays = static_cast<int>(service_day_model.select(rng, person, household));
        routine.amountOfImmobileDays = static_cast<int>(immobile_day_model.select(rng, person, household, routine));
        routine.averageAmountOfTours = static_cast<int>(avg_touramount_model.select(rng, person, household)) + 1;
        routine.averageAmountOfActivities = static_cast<int>(avg_activityamount_model.select(rng, person, household)) + 1;
        return routine;
    }
}
