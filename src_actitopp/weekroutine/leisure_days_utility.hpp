//
// Created by fi7528 on 31.10.2026.
//

#ifndef FASTCHOICEMODEL_LEISURE_DAYS_UTILITY_HPP
#define FASTCHOICEMODEL_LEISURE_DAYS_UTILITY_HPP
#include <cwchar>

#include "OffsetBuilder.hpp"
#include "week_routine.hpp"
inline constexpr std::array<float, 21 * 8> leisureDayWeights = {
    0.0f, 0.7714f, 1.005f, 1.3068f, 1.3841f, 1.2402f, 1.0663f, 0.9369f, // base,

    0.0f, -0.1966f, -0.0281f, -0.212f, -0.248f, -0.3081f, -0.4165f, -0.5151f, // employmentIsEarning, FULLTIME
    0.0f, -0.1966f, -0.0281f, -0.212f, -0.248f, -0.3081f, -0.4165f, -0.5151f, // employmentIsEarning, PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // EmploymentCategory::NOT_EARNING
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // EmploymentCategory::VOCATIONAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // EmploymentCategory::RETIRED
    0.0f, -0.2525f, 0.0364f, -0.0352f, -0.1466f, 0.0997f, 0.0254f, -0.5478f, // emplomentStudent,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // EmploymentCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // ageIn10to17
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // ageIn51to60
    0.0f, 0.0147f, 0.1588f, 0.1633f, 0.2794f, 0.3593f, 0.4184f, 0.4617f, // ageIn61To70,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // AgeCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // AreaCategory::CONURBATION,
    0.0f, -0.3753f, -0.4818f, -0.5532f, -0.8125f, -1.0029f, -1.3017f, -0.9691f, // AreaCategory::RURAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // AreaCategory::OTHER,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // Not household has children below 10
    0.0f, 0.213f, 0.364f, 0.3833f, 0.3782f, 0.2191f, 0.1361f, -0.0764f, // householdHasChildenBelowAge10,
    0.0f, -0.0057f, -0.0381f, -0.0663f, -0.1161f, -0.1402f, -0.1811f, -0.2329f, // amountOfWorkingDays
};


struct LeisureDaysUtility {
    static constexpr std::size_t alternative_count = 8;
    static constexpr int employment_offset = 1;
    static constexpr int areatype_offset = employment_offset + EMPLOYMENT_ENUM_SIZE;
    static constexpr int children_offset = areatype_offset + AREATYPE_ENUM_SIZE;
    static constexpr int age_offset = children_offset + BOOLEAN_EXPRESSION;
    static constexpr int amount_workdays_offset = age_offset + AGE_ENUM_SIZE;
    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        const std::size_t from,
        const std::size_t to,
        float *__restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine
    ) const {
        constexpr std::size_t N = alternative_count;
        // Characteristics
        const auto employment_category = static_cast<std::size_t>(person.employment_category);
        const auto areatype_category = static_cast<std::size_t>(household.area_category);
        const auto age_category = static_cast<std::size_t>(person.age_category);
        const float amount_workingdays =
                static_cast<float>(weekRoutine.amountOfWorkingDays);
        const int has_children_below_10 = household.numMinorsUpTo10 > 0;

        const auto empl = (employment_offset + employment_category);
        const auto area = (areatype_offset + areatype_category);
        const auto child = (children_offset + has_children_below_10);
        const auto age = (age_offset + age_category);
        for (std::size_t a = 0; a < 8; ++a) {
            out[a] =
                    weights[a]
                    + weights[empl * alternative_count + a]
                    + weights[area * alternative_count + a]
                    + weights[child * alternative_count + a]
                    + weights[age * alternative_count + a]
                    + amount_workingdays * weights[amount_workdays_offset * alternative_count + a];
        }
    }
};
#endif //FASTCHOICEMODEL_LEISURE_DAYS_UTILITY_HPP
