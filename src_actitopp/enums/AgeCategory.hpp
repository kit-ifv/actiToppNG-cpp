//
// Created by fi7528 on 31.10.2026.
//

#ifndef FASTCHOICEMODEL_AGECATEGORY_HPP
#define FASTCHOICEMODEL_AGECATEGORY_HPP
#include <cstdint>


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
    UNKNOWN = 0,     // Kotlin code -1 (negative / unknown, or 5 < d <= 50)
    IN_0_TO_5KM = 1, // Kotlin code 1  (d <= 5.0)
    OVER_50KM = 2,   // Kotlin code 2  (d > 50)
};

enum class ActivityType : std::uint8_t {
    WORK = 0,
    LEISURE = 1,
    SHOPPING = 2,
    TRANSPORT = 3,
    HOME = 4,
    EDUCATION = 5,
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
    COUNT,
};
#endif //FASTCHOICEMODEL_AGECATEGORY_HPP