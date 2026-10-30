//
// Created by fi7528 on 30.10.2026.
//

#ifndef FASTCHOICEMODEL_WEEK_ROUTINE_HPP
#define FASTCHOICEMODEL_WEEK_ROUTINE_HPP
#include <algorithm>
#include <cstdint>

enum class AreaType : std::int8_t {
    RURAL = 1, // TODO only conurb and rural are actually used
    PROVINCIAL = 2,
    CITYOUTSKIRT = 3,
    METROPOLITAN = 4,
    CONURBATION = 5, // TODO only conurb and rural are actually used
    UNKNOWN = -1
};

[[nodiscard]]
constexpr AreaType areaTypeFromCode(const int code) noexcept {
    switch (code) {
        case 1: return AreaType::RURAL;
        case 2: return AreaType::PROVINCIAL;
        case 3: return AreaType::CITYOUTSKIRT;
        case 4: return AreaType::METROPOLITAN;
        case 5: return AreaType::CONURBATION;
        default: return AreaType::UNKNOWN;
    }
}

enum class AreaCategory : std::uint8_t {
    RURAL,
    CONURBATION,
    OTHER,
};

constexpr AreaCategory categorize(const AreaType area) noexcept {
    switch (area) {
        case AreaType::RURAL:
            return AreaCategory::RURAL;
        case AreaType::CONURBATION:
            return AreaCategory::CONURBATION;
        default:
            return AreaCategory::OTHER;
    }
}

// TODO Unknown is never used in any table, lookup or elsewhere, so it can be removed to avoid later errors
enum class Gender : std::int8_t {
    MALE = 0,
    FEMALE = 1,
    UNKNOWN = 2,
};

[[nodiscard]]
constexpr Gender genderFromCode(const int code) noexcept {
    switch (code) {
        case 1: return Gender::MALE;
        case 2: return Gender::FEMALE;
        default: return Gender::UNKNOWN;
    }
}

enum class GenderCategory : std::uint8_t {
    MALE,
    OTHER,
};

struct Household {
    std::uint8_t numMinorsUpTo10 = 0;
    std::uint8_t numMinorsBelow18 = 0;
    AreaType areaType = AreaType::UNKNOWN;
    std::uint8_t numberOfCars = 0;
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

[[nodiscard]]
constexpr Employment employmentFromCode(const int code) noexcept {
    switch (code) {
        case 1:  return Employment::FULLTIME;
        case 2:  return Employment::PARTTIME;
        case 3:  return Employment::UNOCCUPIED;
        case 4:  return Employment::STUDENT;
        case 5:  return Employment::VOCATIONAL;
        case 6:  return Employment::HOUSEKEEPER;
        case 7:  return Employment::RETIRED;
        case 21: return Employment::UNKNOWN_21;
        case 22: return Employment::MARGINAL;
        case 40: return Employment::STUDENT_PRIMARY;
        case 41: return Employment::STUDENT_SECONDARY;
        case 42: return Employment::STUDENT_TERTIARY;
        default: return Employment::DEFINITELY_UNKNOWN;
    }
}

// In all choice models these are the only group occurences
enum class EmploymentCategory : std::uint8_t {
    FULLTIME,
    ANY_PARTTIME, // Parttime, Unknown 21 or marginal
    NOT_EARNING, // Unoccupied or Housekeeper
    VOCATIONAL,
    RETIRED,
    STUDENT, // Student with all STUDENT_* modifications.
    OTHER,
};
struct Person {
    std::uint8_t age = 0;
    Gender gender = Gender::UNKNOWN;
    Employment employment = Employment::DEFINITELY_UNKNOWN;

    double commutingDistanceWork = 0.0;
    double commutingDistanceEducation = 0.0;

    bool isAllowedToWork = true;

    [[nodiscard]]
    double maxCommute() const noexcept {
        return std::max(
            commutingDistanceWork,
            commutingDistanceEducation
        );
    }

    [[nodiscard]]
    constexpr bool isAnywayEmployed() const noexcept {
        switch (employment) {
            case Employment::FULLTIME:
            case Employment::PARTTIME:
            case Employment::UNKNOWN_21:
            case Employment::MARGINAL:
            case Employment::VOCATIONAL:
                return true;
            default:
                return false;
        }
    }

    [[nodiscard]]
    constexpr bool isInEducation() const noexcept {
        switch (employment) {
            case Employment::STUDENT:
            case Employment::STUDENT_PRIMARY:
            case Employment::STUDENT_SECONDARY:
            case Employment::STUDENT_TERTIARY:
            case Employment::VOCATIONAL:
                return true;
            default:
                return false;
        }
    }
};

struct WeekRoutine {
    int amountOfWorkingDays = 0;
    int amountOfEducationDays = 0;
    int amountOfLeisureDays = 0;
    int amountOfShoppingDays = 0;
    int amountOfServiceDays = 0;
    int amountOfImmobileDays = 0;
    int averageAmountOfTours = 0;
    int averageAmountOfActivities = 0;

    explicit WeekRoutine(const Person& person);
};

#endif //FASTCHOICEMODEL_WEEK_ROUTINE_HPP
