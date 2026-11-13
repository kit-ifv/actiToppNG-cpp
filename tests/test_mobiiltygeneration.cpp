//
// Created by fi7528 on 12.11.2026.
//

#include "activity_plan.hpp"
#include "week_routine.hpp"
#include "enums/AgeCategory.hpp"
#include "gtest/gtest.h"

struct TestDecisions {
    using Index = mobility::Index;

    std::vector<ActivityType> mainActivities;
    std::vector<Index> precursorTours;
    std::vector<Index> successorTours;
    std::vector<ActivityType> sideTourTypes;
    std::vector<Index> precursorActivities;
    std::vector<Index> successorActivities;
    std::vector<ActivityType> secondaryTypes;

    std::size_t sideTourPos = 0;
    std::size_t precursorActivityPos = 0;
    std::size_t successorActivityPos = 0;
    std::size_t secondaryPos = 0;

    template<class... Args>
    ActivityType main_activity(std::size_t day, const Args &...) {
        return mainActivities.at(day);
    }

    template<class... Args>
    Index precursor_tours(std::size_t day, const Args &...) {
        return precursorTours.at(day);
    }

    template<class... Args>
    Index successor_tours(std::size_t day, const Args &...) {
        return successorTours.at(day);
    }

    template<class... Args>
    ActivityType side_tour_purpose(
        std::size_t, Index, const Args &...
    ) {
        return sideTourTypes.at(sideTourPos++);
    }

    template<class... Args>
    Index precursor_activities(
        std::size_t, Index, const Args &...
    ) {
        return precursorActivities.at(precursorActivityPos++);
    }

    template<class... Args>
    Index successor_activities(
        std::size_t, Index, Index, const Args &...
    ) {
        return successorActivities.at(successorActivityPos++);
    }

    template<class Draft, class Person, class Household, class Routine>
    void secondary_activity_types(
        std::size_t, Index,
        const Draft &,
        const Person &,
        const Household &,
        const Routine &,
        std::span<ActivityType> preceding,
        std::span<ActivityType> following,
        const mobility::MobilityWeek &
    ) {
        for (auto &type: preceding)
            type = secondaryTypes.at(secondaryPos++);

        for (auto &type: following)
            type = secondaryTypes.at(secondaryPos++);
    }
};

TEST(Random, Stuff) {
    TestDecisions decisions{
        // Main activities, Monday through Sunday
        .mainActivities = {
            ActivityType::WORK,
            ActivityType::HOME,
            ActivityType::LEISURE,
            ActivityType::HOME,
            ActivityType::HOME,
            ActivityType::HOME,
            ActivityType::HOME
        },

        // One entry per day (including immobile days)
        .precursorTours = {1, 0, 0, 0, 0, 0, 0},
        .successorTours = {0, 0, 0, 0, 0, 0, 0},

        // One side tour
        .sideTourTypes = {ActivityType::SHOPPING},

        // Two tours: shopping, work
        .precursorActivities = {1, 1, 0},
        .successorActivities = {1, 1, 0},

        // Secondary types in callback order:
        // shopping before, shopping after,
        // work before, work after
        .secondaryTypes = {
            ActivityType::LEISURE,
            ActivityType::LEISURE,
            ActivityType::SHOPPING,
            ActivityType::SHOPPING
        }
    };

    Person person{};
    Household household{};
    WeekRoutine routine{};

    auto week = mobility::generate_mobility_week(
        person, household, routine, decisions
    );
    EXPECT_EQ(week.tracker.countActivities(ActivityType::LEISURE), 3);
    assert(week.tours.size() == 2);
    assert(week.activities.size() == 15);
    assert(week.days[0].mobile());
    assert(!week.days[1].mobile());
}
