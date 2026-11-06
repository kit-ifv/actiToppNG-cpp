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
    static const auto avg_touramount_model = make_logit_choice_model(EducationDaysUtility{});
    static const auto avg_activityamount_model = make_logit_choice_model(EducationDaysUtility{});

    static const ChoiceModel<EducationDaysUtility, MultinomialLogit<8>> educationday_model{
        EducationDaysUtility{},
        MultinomialLogit<8>{}
    };
    thread_local std::mt19937 rng{std::random_device{}()};
    auto values = work_day_model.utilities(person, household);

    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << i << ": " << values[i] << '\n';
    }
    amountOfWorkingDays = static_cast<int>(
        workday_model.select(rng, person, household)
    );
    values = educationday_model.utilities(person, *this);

    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << i << ": " << values[i] << '\n';
    }
    amountOfEducationDays = static_cast<int>(educationday_model.select(rng, person, *this));
}

int main() {
    const Person person = Person::random();
    const Household household = Household::random();
    auto weekroutine = WeekRoutine(person, household);
    std::cout << weekroutine.amountOfWorkingDays << std::endl;
}
