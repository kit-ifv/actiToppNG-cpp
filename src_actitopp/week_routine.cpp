//
// Created by fi7528 on 30.10.2026.
//

#include "week_routine.hpp"

#include <array>
#include <iostream>

#include "working_days_utililty.hpp"
#include "fastchoice/choice_model.hpp"
#include "fastchoice/selection/logit.hpp"


WeekRoutine::WeekRoutine(const Person &person, const Household &household) {
    static const ChoiceModel<WorkingDaysUtility, MultinomialLogit<8> > model{
        WorkingDaysUtility{workingDayWeights.data()},
        MultinomialLogit<8>{}
    };

    thread_local std::mt19937 rng{std::random_device{}()};
    auto values = model.utilities(person, household);

    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << i << ": " << values[i] << '\n';
    }
    amountOfWorkingDays = static_cast<int>(
        model.select(rng, person, household)
    );
}

int main() {
    const Person person = Person::random();
    const Household household = Household::random();
    auto weekroutine = WeekRoutine(person, household);
    std::cout << weekroutine.amountOfWorkingDays << std::endl;
}
