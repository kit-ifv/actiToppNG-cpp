//
// Created by fi7528 on 30.10.2026.
//

#ifndef FASTCHOICEMODEL_WEEK_ROUTINE_HPP
#define FASTCHOICEMODEL_WEEK_ROUTINE_HPP
#include <algorithm>
#include <array>
#include <cstdint>
#include <random>

#include "enums/AgeCategory.hpp"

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


struct Household {
    std::uint8_t numMinorsUpTo10 = 0;
    std::uint8_t numMinorsBelow18 = 0;
    AreaType areaType = AreaType::UNKNOWN;
    AreaCategory area_category = AreaCategory::COUNT;
    std::uint8_t numberOfCars = 0;
    void validate() {
        area_category = categorize(areaType);
    }
    template<class RNG>
    static Household random(RNG &rng) {
        Household h{};

        h.numMinorsBelow18 = static_cast<std::uint8_t>(
            std::uniform_int_distribution<int>(0, 4)(rng)
        );

        h.numMinorsUpTo10 = static_cast<std::uint8_t>(
            std::uniform_int_distribution<int>(0, 4)(rng)
        );

        h.numberOfCars = static_cast<std::uint8_t>(
            std::uniform_int_distribution<int>(0, 3)(rng)
        );

        h.areaType = static_cast<AreaType>(
            std::uniform_int_distribution<int>(0, 4)(rng)
        );

        // Derive the category from the area type.
        switch (h.areaType) {
            case AreaType::RURAL:
                h.area_category = AreaCategory::RURAL;
                break;
            case AreaType::CONURBATION:
                h.area_category = AreaCategory::CONURBATION;
                break;
            default:
                h.area_category = AreaCategory::OTHER;
        }

        return h;
    }
};


[[nodiscard]]
constexpr Employment employmentFromCode(const int code) noexcept {
    switch (code) {
        case 1: return Employment::FULLTIME;
        case 2: return Employment::PARTTIME;
        case 3: return Employment::UNOCCUPIED;
        case 4: return Employment::STUDENT;
        case 5: return Employment::VOCATIONAL;
        case 6: return Employment::HOUSEKEEPER;
        case 7: return Employment::RETIRED;
        case 21: return Employment::UNKNOWN_21;
        case 22: return Employment::MARGINAL;
        case 40: return Employment::STUDENT_PRIMARY;
        case 41: return Employment::STUDENT_SECONDARY;
        case 42: return Employment::STUDENT_TERTIARY;
        default: return Employment::DEFINITELY_UNKNOWN;
    }
}

constexpr EmploymentCategory employmentCategoryFrom(Employment value) noexcept {
    switch (value) {
        case Employment::FULLTIME:
            return EmploymentCategory::FULLTIME;
        case Employment::PARTTIME:
        case Employment::MARGINAL:
        case Employment::UNKNOWN_21:
            return EmploymentCategory::ANY_PARTTIME;
        case Employment::HOUSEKEEPER:
        case Employment::UNOCCUPIED:
            return EmploymentCategory::NOT_EARNING;
        case Employment::STUDENT:
        case Employment::STUDENT_PRIMARY:
        case Employment::STUDENT_SECONDARY:
        case Employment::STUDENT_TERTIARY:
            return EmploymentCategory::STUDENT;
        case Employment::VOCATIONAL:
            return EmploymentCategory::VOCATIONAL;
        case Employment::RETIRED:
            return EmploymentCategory::RETIRED;
        default:
            return EmploymentCategory::OTHER;
    }
}

constexpr  AgeCategory ageCategoryFrom(uint8_t age) noexcept {
    if (age < 10) return AgeCategory::OTHER;
    if (age <= 17) return AgeCategory::ageIn10to17;
    if (age <= 25) return AgeCategory::ageIn18To25;
    if (age <= 35) return AgeCategory::ageIn26To35;
    if (age <= 50) return AgeCategory::ageIn36To50;
    if (age <= 60) return AgeCategory::ageIn51to60;
    if (age <= 70) return AgeCategory::ageIn61to70;
    return AgeCategory::OTHER;
}
constexpr CommuteDistanceCategory commuteDistanceCategoryFrom(double distance) noexcept {
    if (distance <= 5.0 && distance >= 0.0)
        return CommuteDistanceCategory::IN_0_TO_5KM;

    if (distance > 50.0)
        return CommuteDistanceCategory::OVER_50KM;

    return CommuteDistanceCategory::UNKNOWN;
}
struct Person {
    std::uint8_t age = 0;
    Gender gender = Gender::UNKNOWN;
    Employment employment = Employment::DEFINITELY_UNKNOWN;
    EmploymentCategory employment_category = EmploymentCategory::COUNT;
    AgeCategory age_category = AgeCategory::COUNT;
    double commutingDistanceWork = 0.0;
    double commutingDistanceEducation = 0.0;
    CommuteDistanceCategory commute_distance_category = CommuteDistanceCategory::COUNT; // TODO make sure this is set

    bool isAllowedToWork = true;

    void validate() {
        age_category = ageCategoryFrom(age);
        employment_category = employmentCategoryFrom(employment);
        commute_distance_category = commuteDistanceCategoryFrom(maxCommute());
    }
    void setEmployment(Employment value) {
        employment = value;
        employment_category = employmentCategoryFrom(value);
    }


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

    template<class RNG>
    static Person random(RNG &rng) {
        Person p{};
        p.age = std::uniform_int_distribution<int>(10, 100)(rng);
        p.gender = static_cast<Gender>(
            std::uniform_int_distribution<int>(0, 1)(rng)
        );
        p.employment = static_cast<Employment>(
            std::uniform_int_distribution<int>(0, 11)(rng)
        );
        p.commutingDistanceWork = std::uniform_real_distribution<double>(0, 1)(rng);
        p.commutingDistanceEducation = std::uniform_real_distribution<double>(0, 1)(rng);
        return p;
    }
};

inline constexpr std::array<float, 8 * 22> workingDayWeights = {
    0.0, -2.6967, -3.7312, -4.9095, -5.2542, -5.206, -5.7256, -18.3579, // Base
    0.0, 1.3924, 2.2435, 3.2366, 4.5024, 5.4192, 4.9968, 4.8243, // Fulltime
    0.0, 1.9951, 3.2298, 3.9843, 4.5377, 4.5107, 4.2828, 4.3736, // Parttime
    0.0, 0.4496, 0.471, 0.7842, 1.2901, 1.1691, 0.8078, -10.176, // Student
    0.0, 0.4207, 0.5813, 1.4839, 2.5183, 2.164, 1.3241, 2.1563, // Vocational
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, // Retired
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, // Student
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, // Other
    0.0, -0.6668, -1.3165, -1.3236, -1.0378, -0.794, -1.9561, 1.1626, //ageIn10to17
    0.0, 0.5526, 1.0806, 1.3074, 1.2678, 1.75, 0.9081, 12.1348, //ageIn18To25
    0.0, 0.8903, 1.315, 2.0831, 1.977, 2.1937, 1.4656, 12.5538, //ageIn26To35
    0.0, 0.484, 1.0986, 1.9625, 1.9111, 2.2435, 1.361, 12.6949, //ageIn36To50
    0.0, 0.2741, 0.4613, 1.3826, 1.3704, 1.649, 0.7854, 12.265, //ageIn51to60
    0.0, 0.0507, 0.2806, 0.7616, 0.5493, 0.5787, -0.0174, 11.5783, //ageIn61to70
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, //OTHER
    0.0, 0.0963, 0.0951, 0.2233, 0.2128, 0.1144, -0.2214, -0.3178, // Conurbation
    0.0, 0.2612, -0.3103, -0.337, 0.1159, 0.2653, 0.5503, 0.5613, // Rural
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, // OTHER
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, // No children
    0.0, -0.2274, -0.2287, -0.5606, -0.5594, -0.4192, -0.7847, -0.7393, // Has Children
    0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, //OTHER
    0.0, 0.2584, 0.3238, 0.3756, 0.229, 0.3755, 0.6314, 0.0489, // Gender: Male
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

    template<std::uniform_random_bit_generator RNG>
    WeekRoutine(
        const Person &person,
        const Household &household,
        RNG &rng
    );


    WeekRoutine() = default;
};

// Kotlin: person.maxCommute.let {
//     if (it < 0) -1 else if (it <= 5.0) 1 else if (it > 50) 2 else -1 }
inline CommuteDistanceCategory commuteDistanceCategory(const Person &person) {
    const float maxCommute = std::max(
        static_cast<float>(person.commutingDistanceWork),
        static_cast<float>(person.commutingDistanceEducation));

    if (maxCommute < 0.0f) return CommuteDistanceCategory::UNKNOWN;
    if (maxCommute <= 5.0f) return CommuteDistanceCategory::IN_0_TO_5KM;
    if (maxCommute > 50.0f) return CommuteDistanceCategory::OVER_50KM;
    return CommuteDistanceCategory::UNKNOWN;
}
#endif //FASTCHOICEMODEL_WEEK_ROUTINE_HPP
