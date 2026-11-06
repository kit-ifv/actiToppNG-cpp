#include <array>
#include <gtest/gtest.h>

#include "week_routine.hpp"
#include "../src_actitopp/weekroutine/working_days_utililty.hpp"
#include "fastchoice/choice_model.hpp"
#include "fastchoice/selection/logit.hpp"

TEST(WorkingDays, FulltimeMaleWithChildren) {
    Person person{};
    person.age = 15;
    person.age_category = AgeCategory::ageIn10to17;
    person.employment_category = EmploymentCategory::FULLTIME;
    person.gender = Gender::MALE;

    Household household{};
    household.area_category = AreaCategory::CONURBATION;
    household.numMinorsUpTo10 = 1;

    const ChoiceModel<WorkingDaysUtility, MultinomialLogit<8>> model{
        WorkingDaysUtility{workingDayWeights.data()},
        MultinomialLogit<8>{}
    };

    const auto utilities = model.utilities(person, household);

    EXPECT_NEAR(utilities[1], -1.8438, 1e-5);
    EXPECT_DOUBLE_EQ(utilities[0], 0.0);
}

TEST(WorkingDays, ReferenceCategories) {
    // Another test with different person and household
}