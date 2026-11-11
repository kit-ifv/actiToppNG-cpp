//
// Created by fi7528 on 30.10.2026.
//

#include "week_routine.hpp"

#include <array>
#include <iostream>

#include "weekroutine/education_days_utility.hpp"
#include "weekroutine/work_days_utility.hpp"
#include "fastchoice/choice_model.hpp"
#include "fastchoice/selection/logit.hpp"
#include "weekroutine/avg_activityamount_utility.hpp"
#include "weekroutine/avg_touramount_utility.hpp"
#include "weekroutine/immobile_days_utility.hpp"
#include "weekroutine/leisure_days_utility.hpp"
#include "weekroutine/service_days_utility.hpp"
#include "weekroutine/shopping_days_utility.hpp"


WeekRoutine::WeekRoutine(const Person &person, const Household &household) {
    static const auto work_day_model = make_logit_choice_model(WorkingDaysUtility{});
    static const auto education_day_model = make_logit_choice_model(EducationDaysUtility{});
    static const auto leisure_day_model = make_logit_choice_model(LeisureDaysUtility{});
    static const auto shopping_day_model = make_logit_choice_model(ShoppingDaysUtility{});
    static const auto service_day_model = make_logit_choice_model(ServiceDaysUtility{});
    static const auto immobile_day_model = make_logit_choice_model(ImmobileDaysUtility{});
    static const auto avg_touramount_model = make_logit_choice_model(TourAmountUtility{});
    static const auto avg_activityamount_model = make_logit_choice_model(ActivityAmountUtility{});
    thread_local std::mt19937 rng{std::random_device{}()};

    amountOfWorkingDays = static_cast<int>(work_day_model.select(rng, person, household));
    amountOfEducationDays = static_cast<int>(education_day_model.select(rng, person, *this));
    amountOfLeisureDays = static_cast<int>(leisure_day_model.select(rng, person, household, *this));
    amountOfShoppingDays = static_cast<int>(shopping_day_model.select(rng, person, household, *this));
    amountOfServiceDays = static_cast<int>(service_day_model.select(rng, person, household, *this));
    amountOfImmobileDays = static_cast<int>(immobile_day_model.select(rng, person, household, *this));
    averageAmountOfTours = static_cast<int>(avg_touramount_model.select(rng, person, household, *this));
    averageAmountOfActivities = static_cast<int>(avg_activityamount_model.select(rng, person, household, *this));
}

int main() {
    const Person person = Person::random();
    const Household household = Household::random();
    auto weekroutine = WeekRoutine(person, household);
    std::cout << weekroutine.amountOfWorkingDays << std::endl;
}
