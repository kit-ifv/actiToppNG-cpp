/*
    inline constexpr std::array<float, 15 * 8> CommentedParameters = {
        0.0f, -2.6967f, -3.7312f, -4.9095f, -5.2542f, -5.206f, -5.7256f, -18.3579f, // base,
0.0f, 1.3924f, 2.2435f, 3.2366f, 4.5024f, 5.4192f, 4.9968f, 4.8243f, // employmentFullTime,
0.0f, 1.9951f, 3.2298f, 3.9843f, 4.5377f, 4.5107f, 4.2828f, 4.3736f, // employmentPartTime,
0.0f, 0.4496f, 0.471f, 0.7842f, 1.2901f, 1.1691f, 0.8078f, -10.176f, // employmentStudent,
0.0f, 0.4207f, 0.5813f, 1.4839f, 2.5183f, 2.164f, 1.3241f, 2.1563f, // employmentVocational,
0.0f, -0.6668f, -1.3165f, -1.3236f, -1.0378f, -0.794f, -1.9561f, 1.1626f, // ageIn10to17,
0.0f, 0.5526f, 1.0806f, 1.3074f, 1.2678f, 1.75f, 0.9081f, 12.1348f, // ageIn18To25,
0.0f, 0.8903f, 1.315f, 2.0831f, 1.977f, 2.1937f, 1.4656f, 12.5538f, // ageIn26To35,
0.0f, 0.484f, 1.0986f, 1.9625f, 1.9111f, 2.2435f, 1.361f, 12.6949f, // ageIn36To50,
0.0f, 0.2741f, 0.4613f, 1.3826f, 1.3704f, 1.649f, 0.7854f, 12.265f, // ageIn51to60,
0.0f, 0.0507f, 0.2806f, 0.7616f, 0.5493f, 0.5787f, -0.0174f, 11.5783f, // ageIn61to70,
0.0f, 0.0963f, 0.0951f, 0.2233f, 0.2128f, 0.1144f, -0.2214f, -0.3178f, // areaTypeConurburation,
0.0f, 0.2612f, -0.3103f, -0.337f, 0.1159f, 0.2653f, 0.5503f, 0.5613f, // areaTypeRural,
0.0f, -0.2274f, -0.2287f, -0.5606f, -0.5594f, -0.4192f, -0.7847f, -0.7393f, // householdHasChildenBelowAge10,
0.0f, 0.2584f, 0.3238f, 0.3756f, 0.229f, 0.3755f, 0.6314f, 0.0489f, // genderIsMale
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 22 * 8> WorkingDaysUtilityPackedWeights{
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
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | GENDER: GENDER == false
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | GENDER: GENDER == true
};


inline constexpr auto WorkingDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(WorkingDaysUtilityPackedWeights);

template<bool Padded>
struct WorkingDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 22;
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
    static constexpr std::size_t GENDER_OFFSET = 20;
    static constexpr std::size_t GENDER_ROWS = 2;
    const float* __restrict weights =
        Padded ? WorkingDaysUtilitySimdWeights.data() : WorkingDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household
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
                + weights[genderRow * stride + a];
        }
    }
};

using WorkingDaysUtility = WorkingDaysUtilityImpl<fastchoice::simd_padding>;
