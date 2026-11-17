//
// Created by fi7528 on 30.10.2026.
//

#include "week_routine.hpp"

#include <array>
#include <iostream>

#include "activity_plan_durations.hpp"
#include "activity_plan_starttimes.hpp"
#include "execution/duration_calculator.hpp"
#include "execution/mobility_decisions.hpp"
#include "weekroutine/education_days_utility.hpp"
#include "weekroutine/work_days_utility.hpp"
#include "fastchoice/choice_model.hpp"
#include "weekroutine/avg_activityamount_utility.hpp"
#include "weekroutine/avg_touramount_utility.hpp"
#include "weekroutine/immobile_days_utility.hpp"
#include "weekroutine/leisure_days_utility.hpp"
#include "weekroutine/service_days_utility.hpp"
#include "weekroutine/shopping_days_utility.hpp"
#include "activity_plan_starttimes.hpp"

template<std::uniform_random_bit_generator RNG>
WeekRoutine::WeekRoutine(const Person &person, const Household &household, RNG& rng) {
    static const auto work_day_model = make_logit_choice_model(WorkingDaysUtility{});
    static const auto education_day_model = make_logit_choice_model(EducationDaysUtility{});
    static const auto leisure_day_model = make_logit_choice_model(LeisureDaysUtility{});
    static const auto shopping_day_model = make_logit_choice_model(ShoppingDaysUtility{});
    static const auto service_day_model = make_logit_choice_model(ServiceDaysUtility{});
    static const auto immobile_day_model = make_logit_choice_model(ImmobileDaysUtility{});
    static const auto avg_touramount_model = make_logit_choice_model(TourAmountUtility{});
    static const auto avg_activityamount_model = make_logit_choice_model(ActivityAmountUtility{});

    amountOfWorkingDays = static_cast<int>(work_day_model.select(rng, person, household));
    amountOfEducationDays = static_cast<int>(education_day_model.select(rng, person, *this));
    amountOfLeisureDays = static_cast<int>(leisure_day_model.select(rng, person, household, *this));
    amountOfShoppingDays = static_cast<int>(shopping_day_model.select(rng, person, household, *this));
    amountOfServiceDays = static_cast<int>(service_day_model.select(rng, person,household));
    amountOfImmobileDays = static_cast<int>(immobile_day_model.select(rng, person, household, *this));
    averageAmountOfTours = static_cast<int>(avg_touramount_model.select(rng, person, household));
    averageAmountOfActivities = static_cast<int>(avg_activityamount_model.select(rng, person, household));
}
bool none_is_unassigned(const mobility::MobilityWeek& week) {
    return std::ranges::none_of(week.activities, [](const auto& item) {
        return item.type == ActivityType::UNASSIGNED;
    });

}

int main() {

    std::mt19937 rng{42};
    const Person person = Person::random(rng);
    const Household household = Household::random(rng);
    auto routine = WeekRoutine(person, household, rng);
    // Instantiate your concrete implementations.
    // These types still need to be supplied by your project.
    auto decisions = mobility::MobilityDecisions{};
    mobility::BudgetFunctions budgetFunctions  = mobility::BudgetFunctions{};
    // DurationCalculator durationCalculator;
    // StartTimeCalculator startTimeCalculator;

    // 2. Generate mobility structure and activity types.
    mobility::MobilityWeek week = mobility::generate_mobility_week(
        person, household, routine, decisions
    );

    // 3. Generate weekly time budgets.
    const mobility::TimeBudgets budgets = mobility::generate_time_budgets(
        person, household, routine, week
    );
    std::cout << budgets.educationBudget << std::endl;

    mobility::DurationCalculator durationCalculator{};

    assert(none_is_unassigned(week));
    // assert(mobility::validateActivityTracker(week));
    // 4. Assign activity durations.
    mobility::generate_durations(
        person, household, routine,
        durationCalculator, budgets, week
    );
    mobility::StartTimeCalculator functions{};
    //
    // 5. Assign activity start times.
    functions.generate_start_times(
        person, household, routine,
        functions, budgets, week
    );

    return 0;
}


