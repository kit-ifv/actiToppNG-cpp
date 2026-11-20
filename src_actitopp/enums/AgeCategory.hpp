//
// Created by fi7528 on 31.10.2026.
//

#ifndef FASTCHOICEMODEL_AGECATEGORY_HPP
#define FASTCHOICEMODEL_AGECATEGORY_HPP
#include <cstdint>
#include <numeric>


/*
 *  Start a list of all the choice models that use this classification, so that later
 *  changes can be tracked and registered:
 *
 *  - Workday
 *  - Education
 *
 */
enum class AgeCategory: std::uint8_t {
    ageIn10to17,
    ageIn18To25,
    ageIn26To35,
    ageIn36To50,
    ageIn51to60,
    ageIn61to70,
    OTHER,
    COUNT,
};

// In all choice models these are the only group occurences

/*
 *  Start a list of all the choice models that use this classification, so that later
 *  changes can be tracked and registered:
 *
 *  - Workday
 *  - Education
 *  - Leisure
 *
 */
enum class EmploymentCategory : std::uint8_t {
    FULLTIME,
    ANY_PARTTIME, // Parttime, Unknown 21 or marginal
    NOT_EARNING, // Unoccupied or Housekeeper
    VOCATIONAL,
    RETIRED,
    STUDENT, // Student with all STUDENT_* modifications.
    OTHER,
    COUNT,
};



static constexpr std::size_t SINGULAR_EXPRESSION = 1;
static constexpr std::size_t BOOLEAN_EXPRESSION = 2;
static constexpr std::size_t EMPLOYMENT_ENUM_SIZE = 7;
static constexpr std::size_t AGE_ENUM_SIZE = 7;
static constexpr std::size_t AREATYPE_ENUM_SIZE = 3;
/*
 *  Start a list of all the choice models that use this classification, so that later
 *  changes can be tracked and registered:
 *
 *  - Workday
 *
 */
enum class GenderCategory : std::uint8_t {
    MALE,
    OTHER,
    COUNT,
};

/*
 *  Start a list of all the choice models that use this classification, so that later
 *  changes can be tracked and registered:
 *
 *  - Workday
 *
 */
enum class AreaCategory : std::uint8_t {
    CONURBATION,
    RURAL,
    OTHER,
    COUNT,
};

enum class CommuteDistanceCategory : std::uint8_t {
    UNKNOWN = 0, // Kotlin code -1 (negative / unknown, or 5 < d <= 50)
    IN_0_TO_5KM = 1, // Kotlin code 1  (d <= 5.0)
    OVER_50KM = 2, // Kotlin code 2  (d > 50)
    COUNT
};

enum class WeekTimeBudgetCategory : std::size_t {
    CATEGORY_1 = 0,
    CATEGORY_2 = 1,
    CATEGORY_3 = 2,
    CATEGORY_4 = 3,
    CATEGORY_5 = 4,
    OTHER = 5
};

enum class ActivityType : std::uint8_t {
    WORK = 0,
    LEISURE = 1,
    SHOPPING = 2,
    TRANSPORT = 3,
    HOME = 4,
    EDUCATION = 5,
    UNASSIGNED = 6
};
constexpr std::array<int, 6> defaultActivityTimes {472, 130, 41, 15, 278, 340};
constexpr auto defaultActivityTimesSum = std::accumulate(defaultActivityTimes.begin(), defaultActivityTimes.end(), 0);

constexpr int defaultActivityTime(ActivityType type) {
    switch (type) {
        case ActivityType::EDUCATION: return 340;
        case ActivityType::LEISURE:   return 130;
        case ActivityType::SHOPPING:  return 41;
        case ActivityType::TRANSPORT: return 15;
        case ActivityType::WORK:      return 472;
        default:                      return 278;
    }
}

enum class PositionCategory : std::uint8_t {
    BEFORE = 0,
    OTHER = 1,
    AFTER = 2,
};

enum class ActsInTour: std::uint8_t {
    ONE = 0,
    TWO = 1,
    THREE = 2,
    FOUR = 3,
    OTHER = 4
};

enum class TourNumber : std::uint8_t {
    ONE = 0,
    TWO = 1,
    THREE = 2,
    OTHER = 3
};

// For both precursor and successor;
enum class PreviousDayTourAmounts : std::uint8_t {
    ONE = 0,
    TWO = 1,
    OTHER = 2,
};

enum class NumberOfActsInDay: std::uint8_t {
    ONE = 0,
    TWO = 1,
    THREE = 2,
    FOUR = 3,
    FIVE = 4,
    SIX = 5,
    OTHER = 6
};

enum class CountOfSpecificAct: std::uint8_t {
    ONE = 0,
    TWO = 1,
    THREE = 2,
    FOUR = 3,
    FIVE = 4,
    SIX = 5,
    OTHER = 6
};

enum class NumberOfToursInDay: std::uint8_t {
    ONE = 0,
    TWO = 1,
    THREE = 2,
    OTHER = 3,
};

enum class SpecificTourStartBlock: std::uint8_t {
    SIX_TO_SEVEN = 0,
    SEVEN_TO_EIGHT = 1,
    OTHER = 2,
};

enum class AverageTimePerActivity: std::uint8_t {
    avg1bis14min,
    avg15bis29min,
    avg30bis59min,
    avg60bis119min,
    avg120bis179min,
    avg180bis239min,
    avg240bis299min,
    avg300bis359min,
    avg360bis419min,
    avg420bis479min,
    OTHER
};

enum class AverageNumberActivities: std::uint8_t {
    ONE = 0,
    TWO = 1,
    THREE = 2,
    OTHER = 3,
};

enum class AverageNumberTours: std::uint8_t {
    ONE = 0,
    TWO = 1,
    OTHER = 2,
};

enum class EndOfPreviousTour: std::uint8_t {
    Std_12,
    Std_13,
    Std_14,
    Std_15,
    Std_16,
    Std_17,
    Std_18,
    Std_19,
    Std_20,
    OTHER
};
enum class DurationOfMainActOfDay: std::uint8_t {
    dur4bis6std,
    dur6bis8std,
    dur8bis10std,
    dur10bis12std,
    dur12bis14std,
    durueber14std,
    OTHER
};

enum class DurationActInTour: std::uint8_t {
    dur0bis2std,
    dur2bis4std,
    dur4bis6std,
    dur6bis8std,
    dur8bis10std,
    dur10bis12std,
    OTHER,
};

enum class NumberActivitiesBeforeMainActivity: std::uint8_t {
    ONE,
    TWO,
    THREE,
    OTHER
};

enum class ExoticDayCount: std::uint8_t {
    NONE = 0,
    ONE = 1,
    FIVE = 2,
    OTHER = 3,
};
enum class Weekday : std::uint8_t {
    MONDAY = 0,
    TUESDAY = 1,
    WEDNESDAY = 2,
    THURSDAY = 3,
    FRIDAY = 4,
    SATURDAY = 5,
    SUNDAY = 6,
};

enum class Employment : std::int8_t {
    FULLTIME,
    PARTTIME,
    UNOCCUPIED,
    STUDENT,
    VOCATIONAL,
    HOUSEKEEPER,
    RETIRED,
    UNKNOWN_21,
    MARGINAL,
    STUDENT_PRIMARY,
    STUDENT_SECONDARY,
    STUDENT_TERTIARY,
    DEFINITELY_UNKNOWN,
};
#endif //FASTCHOICEMODEL_AGECATEGORY_HPP
