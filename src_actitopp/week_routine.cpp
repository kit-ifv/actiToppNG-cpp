//
// Created by fi7528 on 30.10.2026.
//

#include "week_routine.hpp"

#include <array>
#include <iostream>

#include "weekroutine/education_days_utility.hpp"
#include "weekroutine/working_days_utililty.hpp"
#include "fastchoice/choice_model.hpp"
#include "fastchoice/selection/logit.hpp"


WeekRoutine::WeekRoutine(const Person &person, const Household &household) {
    static const ChoiceModel<WorkingDaysUtility, MultinomialLogit<8> > workday_model{
        WorkingDaysUtility{workingDayWeights.data()},
        MultinomialLogit<8>{}
    };
    static const ChoiceModel<EducationDaysUtility, MultinomialLogit<8> > educationday_model{
        EducationDaysUtility{educationDayWeights.data()},
        MultinomialLogit<8>{}
    };
    thread_local std::mt19937 rng{std::random_device{}()};
    auto values = workday_model.utilities(person, household);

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
