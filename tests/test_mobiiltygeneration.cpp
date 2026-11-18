

#include "activity_plan.hpp"
#include "enums/AgeCategory.hpp"
#include "gtest/gtest.h"

struct TestDecisions {
    void secondary_activity_types(
        const mobility::DayDraft& day,
        const mobility::TourDraft& tour,
        const mobility::MobilityDraft& draft,
        const Person& person,
        const Household& household,
        const WeekRoutine& routine,
        std::span<ActivityType> preceding,
        std::span<ActivityType> following,
        const mobility::MobilityWeek& week
    ) const {
        std::ranges::fill(preceding, ActivityType::LEISURE);
        std::ranges::fill(following, ActivityType::LEISURE);
    }
};
TEST(MobilityWeek, ProperlyConstructedFromDraft) {

    TestDecisions decisions;
    mobility::MobilityDraft draft;

    // Day 0: WORK main tour, with one predecessor and one successor activity.
    draft.days[0].main_type = ActivityType::WORK;
    draft.days[0].predecessor_tours = 0;
    draft.days[0].successor_tours = 0;
    draft.days[0].tours = {0, 1};
    draft.days[0].main_tour = 0;

    // Day 1: TRANSPORT main tour, followed by a SHOPPING tour.
    draft.days[1].main_type = ActivityType::TRANSPORT;
    draft.days[1].predecessor_tours = 0;
    draft.days[1].successor_tours = 1;
    draft.days[1].tours = {1, 3};
    draft.days[1].main_tour = 1;

    draft.tours = {
        mobility::TourDraft{ActivityType::WORK,     1, 1, 0},
        mobility::TourDraft{ActivityType::TRANSPORT,  0, 1, 0},
        mobility::TourDraft{ActivityType::SHOPPING, 1, 0, 1}
    };
    Person person;
    Household household;
    WeekRoutine routine;



    auto week = mobility::build_mobility_week(
        draft, person, household, routine, decisions
    );

    EXPECT_EQ(11, week.activities.size());
    const std::vector expected = {
        ActivityType::HOME,
        ActivityType::LEISURE,
        ActivityType::WORK,
        ActivityType::LEISURE,
        ActivityType::HOME,
        ActivityType::TRANSPORT,
        ActivityType::LEISURE,
        ActivityType::HOME,
        ActivityType::LEISURE,
        ActivityType::SHOPPING,
        ActivityType::HOME
    };

    std::vector<ActivityType> actual;
    for (const auto& activity : week.activities)
        actual.push_back(activity.type);

    EXPECT_EQ(actual, expected);

    EXPECT_EQ(1440 - 60 - 5, week.days[0].unassigned_minutes);

}