/*
    inline constexpr std::array<float, 10 * 8> CommentedParameters = {
        0.0f, -1.2172f, -2.179f, -3.0977f, -3.758f, -3.9756f, -5.3297f, -6.5684f, // base,
0.0f, -0.1229f, -0.2866f, -0.4666f, -0.7686f, -0.9124f, -0.6603f, -1.3006f, // employmentIsFulltime,
0.0f, 0.2107f, 0.4389f, 0.7064f, 0.7016f, 0.2978f, 0.6219f, 0.2101f, // employmentIsParttime,
0.0f, -1.2521f, -2.0616f, -3.08f, -4.2393f, -4.6221f, -3.9789f, -11.4473f, // ageIn10to17,
0.0f, -0.0203f, -0.0528f, 0.1707f, 0.6319f, 0.9999f, 1.0719f, 1.2377f, // ageIn26to35,
0.0f, 0.0688f, 0.3667f, 0.4437f, 0.8019f, 1.0698f, 1.1898f, 1.442f, // ageIn36to50,
0.0f, -0.1962f, -0.2582f, -0.3219f, -0.2717f, -0.2423f, -0.3103f, -0.347f, // areaTypeIsConurbation,
0.0f, 0.2413f, 0.4494f, 0.6039f, 0.6232f, 0.482f, 0.7116f, 0.7588f, // householdAmountYouths,
0.0f, 0.2955f, 0.4345f, 0.7027f, 1.4051f, 2.4615f, 1.653f, 1.0888f, // householdHasChildren,
0.0f, 0.074f, 0.1216f, 0.2155f, -0.0667f, -0.6287f, -0.5425f, -0.5573f, // isMale
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 23 * 8> ServiceDaysUtilityPackedWeights{
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 0 | BASE: BASE
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: EmploymentCategory::FULLTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: EmploymentCategory::ANY_PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: EmploymentCategory::NOT_EARNING
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: EmploymentCategory::VOCATIONAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: EmploymentCategory::RETIRED
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: EmploymentCategory::STUDENT
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: EmploymentCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: AgeCategory::ageIn10to17
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: AgeCategory::ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: AgeCategory::ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: AgeCategory::ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: AgeCategory::ageIn51to60
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: AgeCategory::ageIn61to70
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: AgeCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AREA: AreaCategory::CONURBATION
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | AREA: AreaCategory::RURAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: AreaCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | HASMINORS: HASMINORS == false
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | HASMINORS: HASMINORS == true
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | AMOUNT_YOUTHS: AMOUNT_YOUTHS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | GENDER: GENDER == false
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | GENDER: GENDER == true
};


inline constexpr auto ServiceDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(ServiceDaysUtilityPackedWeights);

template<bool Padded>
struct ServiceDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 23;
    static constexpr std::size_t category_count = 5;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t AREA_ROWS = 3;
    static constexpr std::size_t HASMINORS_OFFSET = 18;
    static constexpr std::size_t HASMINORS_ROWS = 2;
    static constexpr std::size_t AMOUNT_YOUTHS_OFFSET = 20;
    static constexpr std::size_t AMOUNT_YOUTHS_ROWS = 1;
    static constexpr std::size_t GENDER_OFFSET = 21;
    static constexpr std::size_t GENDER_ROWS = 2;
    const float* __restrict weights =
        Padded ? ServiceDaysUtilitySimdWeights.data() : ServiceDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine
    ) const {
        const auto employmentIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentIndex;

        const auto ageIndex = static_cast<std::size_t>(person.age_category);
        assert(ageIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageIndex;

        const auto areaIndex = static_cast<std::size_t>(household.area_category);
        assert(areaIndex < AREA_ROWS);
        const auto areaRow = AREA_OFFSET + areaIndex;

        const auto hasminorsIndex = (household.numMinorsUpTo10 > 0);
        assert(hasminorsIndex < HASMINORS_ROWS);
        const auto hasminorsRow = HASMINORS_OFFSET + hasminorsIndex;

        const auto amount_youthsValue = (household.numMinorsBelow18);

        const auto genderIndex = (person.gender == Gender::MALE);
        assert(genderIndex < GENDER_ROWS);
        const auto genderRow = GENDER_OFFSET + genderIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[hasminorsRow * stride + a]
                + amount_youthsValue * weights[AMOUNT_YOUTHS_OFFSET * stride + a]
                + weights[genderRow * stride + a];
        }
    }
};

using ServiceDaysUtility = ServiceDaysUtilityImpl<fastchoice::simd_padding>;
