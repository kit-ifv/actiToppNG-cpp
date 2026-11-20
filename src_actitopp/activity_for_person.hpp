//
// Created by fi7528 on 18.11.2026.
//

#ifndef FASTCHOICEMODEL_ACTIVITY_FOR_PERSON_HPP
#define FASTCHOICEMODEL_ACTIVITY_FOR_PERSON_HPP
#include "activity_plan.hpp"
#include "activity_plan_budgets.hpp"
#include "activity_plan_durations.hpp"
#include "activity_plan_routine.hpp"
#include "activity_plan_starttimes.hpp"
#include "load_activity_times.hpp"
#include "execution/duration_calculator.hpp"
#include "execution/mobility_decisions.hpp"


template<std::uniform_random_bit_generator RNG>
mobility::MobilityWeek generate_person(Person& person, Household& household, RNG& rng) {
    person.validate();
    household.validate();
    const WeekRoutine routine = mobility::generate_routine(person, household, rng);

    mobility::MobilityDecisions decisions{rng};

    mobility::MobilityWeek week = mobility::generate_mobility_week(
        person, household, routine, decisions
    );

    const mobility::TimeBudgets budgets = mobility::generate_time_budgets(
        person, household, routine, week, rng
    );

    mobility::load_activity_times(person, budgets, week);

    mobility::DurationCalculator durationCalculator{rng};


    mobility::generate_durations(
        person, household, routine,
        durationCalculator, budgets, week
    );

    mobility::StartTimeCalculator startCalculator{rng};

    startCalculator.generate_start_times(
        person, household, routine,
        startCalculator, budgets, week
    );
    return week;
}


#endif //FASTCHOICEMODEL_ACTIVITY_FOR_PERSON_HPP