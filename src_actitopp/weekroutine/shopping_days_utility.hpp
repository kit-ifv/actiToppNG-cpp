/*
    inline constexpr std::array<float, 10 * 8> CommentedParameters = {
        0.0f, 0.9053f, 1.6032f, 1.8425f, 1.8553f, 1.662f, 0.9768f, -0.5037f, // base,
0.0f, 0.0556f, 0.0908f, -0.0876f, -0.2713f, -0.3127f, -0.4578f, -0.2544f, // employmentIsEarning,
0.0f, -0.0939f, -0.4189f, -0.8263f, -1.0863f, -1.2827f, -1.5374f, -1.0175f, // emplomentStudent,
0.0f, -0.1432f, -0.7189f, -0.9395f, -1.0351f, -1.2987f, -2.738f, -0.9605f, // employmentVocational,
0.0f, -0.2341f, -0.7975f, -1.3385f, -1.6907f, -3.1522f, -3.3079f, -11.3719f, // ageIn10To17,
0.0f, 0.1679f, 0.1636f, 0.2795f, 0.3847f, 0.4411f, 0.4446f, 0.6513f, // areaTypeIsConurbation,
0.0f, -0.3859f, -0.3414f, -0.4664f, -0.6626f, -0.648f, -0.8533f, -0.8707f, // areaTypeIsRural,
0.0f, -0.0943f, -0.2019f, -0.2749f, -0.3279f, -0.3836f, -0.435f, -0.4274f, // amountOfWorkingDays,
0.0f, -0.2162f, -0.3122f, -0.4017f, -0.5432f, -0.5795f, -0.5509f, -0.5946f, // amountOfEducationDays,
0.0f, 0.0807f, 0.095f, 0.1456f, 0.1704f, 0.1608f, 0.1825f, 0.1052f, // amountOfLeisureDays
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 21 * 8> ShoppingDaysUtilityPackedWeights{
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 0 | BASE: BASE
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: EmploymentCategory::FULLTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: EmploymentCategory::ANY_PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: EmploymentCategory::NOT_EARNING
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: EmploymentCategory::VOCATIONAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: EmploymentCategory::RETIRED
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: EmploymentCategory::STUDENT
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: EmploymentCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AREA: AreaCategory::CONURBATION
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AREA: AreaCategory::RURAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AREA: AreaCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: AgeCategory::ageIn10to17
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: AgeCategory::ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: AgeCategory::ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: AgeCategory::ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AGE: AgeCategory::ageIn51to60
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | AGE: AgeCategory::ageIn61to70
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AGE: AgeCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | AMOUNT_WORKDAYS: AMOUNT_WORKDAYS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | AMOUNT_EDUCATIONDAYS: AMOUNT_EDUCATIONDAYS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | AMOUNT_LEISUREDAYS: AMOUNT_LEISUREDAYS
};


inline constexpr auto ShoppingDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(ShoppingDaysUtilityPackedWeights);

template<bool Padded>
struct ShoppingDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 21;
    static constexpr std::size_t category_count = 3;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AREA_OFFSET = 8;
    static constexpr std::size_t AREA_ROWS = 3;
    static constexpr std::size_t AGE_OFFSET = 11;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AMOUNT_WORKDAYS_OFFSET = 18;
    static constexpr std::size_t AMOUNT_WORKDAYS_ROWS = 1;
    static constexpr std::size_t AMOUNT_EDUCATIONDAYS_OFFSET = 19;
    static constexpr std::size_t AMOUNT_EDUCATIONDAYS_ROWS = 1;
    static constexpr std::size_t AMOUNT_LEISUREDAYS_OFFSET = 20;
    static constexpr std::size_t AMOUNT_LEISUREDAYS_ROWS = 1;
    const float* __restrict weights =
        Padded ? ShoppingDaysUtilitySimdWeights.data() : ShoppingDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine
    ) const {
        const auto employmentIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentIndex;

        const auto areaIndex = static_cast<std::size_t>(household.area_category);
        assert(areaIndex < AREA_ROWS);
        const auto areaRow = AREA_OFFSET + areaIndex;

        const auto ageIndex = static_cast<std::size_t>(person.age_category);
        assert(ageIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageIndex;

        const auto amount_workdaysValue = (static_cast<float>(weekRoutine.amountOfWorkingDays));

        const auto amount_educationdaysValue = (static_cast<float>(weekRoutine.amountOfEducationDays));

        const auto amount_leisuredaysValue = (static_cast<float>(weekRoutine.amountOfLeisureDays));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[ageRow * stride + a]
                + amount_workdaysValue * weights[AMOUNT_WORKDAYS_OFFSET * stride + a]
                + amount_educationdaysValue * weights[AMOUNT_EDUCATIONDAYS_OFFSET * stride + a]
                + amount_leisuredaysValue * weights[AMOUNT_LEISUREDAYS_OFFSET * stride + a];
        }
    }
};

using ShoppingDaysUtility = ShoppingDaysUtilityImpl<fastchoice::simd_padding>;
