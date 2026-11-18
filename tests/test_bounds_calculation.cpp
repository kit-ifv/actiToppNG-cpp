//
// Created by fi7528 on 17.11.2026.
//

#include "activity_plan.hpp"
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

    auto& day = week.days[0];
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

}