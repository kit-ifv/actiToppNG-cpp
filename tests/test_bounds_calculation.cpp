//
// Created by fi7528 on 17.11.2026.
//

#include "activity_for_person.hpp"
#include "activity_plan.hpp"
#include "activity_plan_budgets.hpp"
#include "activity_plan_durations.hpp"
#include "activity_plan_starttimes.hpp"
#include "execution/duration_calculator.hpp"
#include "execution/mobility_decisions.hpp"
#include "gtest/gtest.h"

TEST(BOUNDS_DURATION, WORKS) {
    mobility::MobilityWeek week;

    using namespace mobility;

    week.activities.resize(5); // HOME, WORK, HOME, SHOPPING, HOME
    week.tours.resize(2);
    week.tripDurations = {10, 15, 20, 25};

    week.activities[1].type = ActivityType::WORK;
    week.activities[1].duration = 120;

    week.activities[3].type = ActivityType::SHOPPING;
    week.activities[3].duration = 60;

    week.tours[0].activities = std::span(week.activities).subspan(1, 1);
    week.tours[1].activities = std::span(week.activities).subspan(3, 1);

    auto &day = week.days[0];
    day.tours = std::span(week.tours);
    day.activities = std::span(week.activities);
    day.main_tour = 0;


    EXPECT_EQ(25, week.tripDurationsOfDay(0));
    EXPECT_EQ(45, week.tripDurationsOfDay(1));


    const auto a = day.requiredDuration(week, 0, 2);
    EXPECT_EQ(230, a);
    EXPECT_EQ(145, day.requiredDuration(week, 0, 1));
    EXPECT_EQ(85, day.requiredDuration(week, 1, 2));
}

TEST(SimulationError, TheFirst) {
    std::mt19937 rng{42};

    Household household{
        .numMinorsUpTo10 = 1,
        .numMinorsBelow18 = 2,
        .areaType = AreaType::CONURBATION,
        .numberOfCars = 2
    };

    Person person{
        .age = 42,
        .gender = Gender::MALE,
        .employment = Employment::FULLTIME,
        .commutingDistanceWork = 1.0,
        .commutingDistanceEducation = 1.0,
        .isAllowedToWork = true
    };

    auto schedule = generate_person(person, household, rng);
}

TEST(SimulationPerson, TheFirst) {
    std::mt19937 rng{42};

    Household household{
        .numMinorsUpTo10 = 1,
        .numMinorsBelow18 = 2,
        .areaType = AreaType::CONURBATION,
        .numberOfCars = 2
    };

    Person person{
        .age = 42,
        .gender = Gender::MALE,
        .employment = Employment::FULLTIME,
        .commutingDistanceWork = 1.0,
        .commutingDistanceEducation = 1.0,
        .isAllowedToWork = true
    };
    person.validate();
    household.validate();

    WeekRoutine routine{};
    routine.amountOfWorkingDays = 5;
    routine.amountOfEducationDays = 0;
    routine.amountOfLeisureDays = 4;
    routine.amountOfShoppingDays = 1;
    routine.amountOfServiceDays = 2;
    routine.amountOfImmobileDays = 1;
    routine.averageAmountOfTours = 2;
    routine.averageAmountOfActivities = 3;

    mobility::MobilityDecisions decisions{rng};


    mobility::MobilityDraft draft;
    draft.days[0].main_type = ActivityType::WORK;
    draft.days[1].main_type = ActivityType::WORK;
    draft.days[2].main_type = ActivityType::WORK;
    draft.days[3].main_type = ActivityType::WORK;
    draft.days[4].main_type = ActivityType::WORK;
    draft.days[5].main_type = ActivityType::LEISURE;
    draft.days[6].main_type = ActivityType::LEISURE;
    draft.tracker.record(0, ActivityType::WORK);
    draft.tracker.record(1, ActivityType::WORK);
    draft.tracker.record(2, ActivityType::WORK);
    draft.tracker.record(3, ActivityType::WORK);
    draft.tracker.record(4, ActivityType::WORK);
    draft.tracker.record(5, ActivityType::LEISURE);
    draft.tracker.record(6, ActivityType::LEISURE);

 //    /* Step 3A: For Each day determine the number of precursor tours. The original code ran through each day in
 // * order. Again introducing side effects, like keeping track of the number of generated tours, so that later
 // * steps can take into account this number. Meaning that we need to store the number of predecessor tours.
 // *
 // */
 //    for (std::size_t d = 0; d < 7; ++d) {
 //        if (auto day_draft = draft.days[d]; day_draft.mobile()) {
 //
 //
 //            day_draft.predecessor_tours = decisions.precursor_tours(
 //                day_draft, draft, person, household, routine);
 //        }
 //    }


    draft.days[5].predecessor_tours = 1; // Result of Kotlin

    // /* Step 3B: Determine the number of successor tours, potentially using the draft information for some shenanignas
    //  * (Up to the decisions implementation)
    //  */
    // for (std::size_t d = 0; d < 7; ++d) {
    //     if (auto day_draft = draft.days[d]; day_draft.mobile()) {
    //         day_draft.successor_tours = decisions.successor_tours(
    //             day_draft, draft, person, household, routine);
    //     }
    // }

    draft.days[0].successor_tours = 1; // Result of Kotlin
    draft.days[2].successor_tours = 1; // Result of Kotlin
    draft.days[3].successor_tours = 1; // Result of Kotlin

    /*
         * We track the amount of tours in our draft: Each mobile day contributes 1 Main tour & the number of
         * predecessor and successor tours which were rolled before. That allows us to reserve the tour vector
         * to the amount of tours that we expect.
         */
    draft.tours.resize(draft.currentTourCount());
    mobility::Index absolute_tour_index = 0;

    for (auto &day: draft.days) {
        day.tours.begin = absolute_tour_index;
        day.tours.end = absolute_tour_index;

        if (!day.mobile())
            continue;

        const mobility::Index tour_count =
                1 + day.predecessor_tours + day.successor_tours;

        day.tours.end = absolute_tour_index + tour_count;
        day.main_tour = day.tours.begin + day.predecessor_tours;

        for (; absolute_tour_index < day.tours.end; ++absolute_tour_index) {
            auto &tour = draft.tours[absolute_tour_index];

            const bool isMainTour =
                    absolute_tour_index == day.main_tour;

            const mobility::Index ordinal =
                    absolute_tour_index - day.tours.begin;

            tour.ordinal = ordinal;

            const ActivityType type = isMainTour
                                          ? day.main_type
                                          : decisions.side_tour_purpose(
                                              day, tour, draft, person, household, routine
                                          );

            assert(type != ActivityType::HOME);
            assert(type != ActivityType::UNASSIGNED);

            if (!isMainTour) {
                draft.tracker.record(day.index, type);
            }
            draft.tours[absolute_tour_index].purpose = type;
        }
    }


    draft.tours[4].purpose = ActivityType::TRANSPORT;
    draft.tours[6].purpose = ActivityType::TRANSPORT;


    draft.tracker.unrecord(2, ActivityType::LEISURE);
    draft.tracker.record(2, ActivityType::TRANSPORT);

    draft.tracker.unrecord(3, ActivityType::SHOPPING);
    draft.tracker.record(3, ActivityType::TRANSPORT);
    for (auto & day: draft.days) {
        EXPECT_TRUE(day.main_type == ActivityType::WORK || day.main_type == ActivityType::LEISURE);
    }


    // Step 5: preserve the two-pass decision order within each day.
    for (const auto &day: draft.days) {
        if (!day.mobile()) continue;
        mobility::DayAmountTracker tracker(day);
        // 5A: Predecessor activity counts for every tour.
        for (mobility::Index t = day.tours.begin; t < day.tours.end; ++t) {
            auto &tour = draft.tours[t];

            tour.predecessors = decisions.precursor_activities(
                day, tour, person, routine, tracker.minimum()
            );
        }

        // 5B: Successor activity counts, using the results from 5A.
        for (mobility::Index t = day.tours.begin; t < day.tours.end; ++t) {
            auto &tour = draft.tours[t];

            tour.successors = decisions.successor_activities(
                day, tour, person, household, routine, tracker.minimum()
            );
        }
    }

    auto week = mobility::build_mobility_week(draft, person, household, routine, decisions);
    mobility::TimeBudgets budgets = mobility::generate_time_budgets(person, household, routine,week, rng);

    mobility::DurationCalculator durationCalculator{rng};
    mobility::load_activity_times(person, budgets, week);
    mobility::generate_durations(person, household, routine, durationCalculator, budgets, week);


}


TEST(Person, TheBudgets) {
    std::mt19937 rng{42};

    Household household{
        .numMinorsUpTo10 = 1,
        .numMinorsBelow18 = 2,
        .areaType = AreaType::CONURBATION,
        .numberOfCars = 2
    };

    Person person{
        .age = 42,
        .gender = Gender::MALE,
        .employment = Employment::FULLTIME,
        .commutingDistanceWork = 1.0,
        .commutingDistanceEducation = 1.0,
        .isAllowedToWork = true
    };
    person.validate();
    household.validate();

    WeekRoutine routine{};
    routine.amountOfWorkingDays = 5;
    routine.amountOfEducationDays = 0;
    routine.amountOfLeisureDays = 4;
    routine.amountOfShoppingDays = 1;
    routine.amountOfServiceDays = 2;
    routine.amountOfImmobileDays = 1;
    routine.averageAmountOfTours = 2;
    routine.averageAmountOfActivities = 3;


}