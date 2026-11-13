#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 176> WorkingDaysUtilityPackedWeights{
    0.0f, -2.6967f, -3.7312f, -4.9095f, -5.2542f, -5.206f, -5.7256f, -18.3579f, // 0 | BASE: 0
    0.0f, 1.3924f, 2.2435f, 3.2366f, 4.5024f, 5.4192f, 4.9968f, 4.8243f, // 1 | EMPLOYMENT: 0
    0.0f, 1.9951f, 3.2298f, 3.9843f, 4.5377f, 4.5107f, 4.2828f, 4.3736f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.4207f, 0.5813f, 1.4839f, 2.5183f, 2.164f, 1.3241f, 2.1563f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.4496f, 0.471f, 0.7842f, 1.2901f, 1.1691f, 0.8078f, -10.176f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, -0.6668f, -1.3165f, -1.3236f, -1.0378f, -0.794f, -1.9561f, 1.1626f, // 8 | AGE: 0
    0.0f, 0.5526f, 1.0806f, 1.3074f, 1.2678f, 1.75f, 0.9081f, 12.1348f, // 9 | AGE: 1
    0.0f, 0.8903f, 1.315f, 2.0831f, 1.977f, 2.1937f, 1.4656f, 12.5538f, // 10 | AGE: 2
    0.0f, 0.484f, 1.0986f, 1.9625f, 1.9111f, 2.2435f, 1.361f, 12.6949f, // 11 | AGE: 3
    0.0f, 0.2741f, 0.4613f, 1.3826f, 1.3704f, 1.649f, 0.7854f, 12.265f, // 12 | AGE: 4
    0.0f, 0.0507f, 0.2806f, 0.7616f, 0.5493f, 0.5787f, -0.0174f, 11.5783f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0963f, 0.0951f, 0.2233f, 0.2128f, 0.1144f, -0.2214f, -0.3178f, // 15 | AREA: 0
    0.0f, 0.2612f, -0.3103f, -0.337f, 0.1159f, 0.2653f, 0.5503f, 0.5613f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | GENDER: 0
    0.0f, 0.2584f, 0.3238f, 0.3756f, 0.229f, 0.3755f, 0.6314f, 0.0489f, // 19 | GENDER: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | HASMINORS: 0
    0.0f, -0.2274f, -0.2287f, -0.5606f, -0.5594f, -0.4192f, -0.7847f, -0.7393f // 21 | HASMINORS: 1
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
    static constexpr std::size_t GENDER_OFFSET = 18;
    static constexpr std::size_t GENDER_ROWS = 2;
    static constexpr std::size_t HASMINORS_OFFSET = 20;
    static constexpr std::size_t HASMINORS_ROWS = 2;
    const float* __restrict weights =
        Padded ? WorkingDaysUtilitySimdWeights.data() : WorkingDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto ageCategoryIndex = static_cast<std::size_t>(person.age_category);
        assert(ageCategoryIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageCategoryIndex;

        const auto areaCategoryIndex = static_cast<std::size_t>(household.area_category);
        assert(areaCategoryIndex < AREA_ROWS);
        const auto areaRow = AREA_OFFSET + areaCategoryIndex;

        const auto genderCategoryIndex = person.gender == Gender::MALE;
        assert(genderCategoryIndex < GENDER_ROWS);
        const auto genderRow = GENDER_OFFSET + genderCategoryIndex;

        const auto hasminorsCategoryIndex = household.numMinorsUpTo10 > 0;
        assert(hasminorsCategoryIndex < HASMINORS_ROWS);
        const auto hasminorsRow = HASMINORS_OFFSET + hasminorsCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[genderRow * stride + a]
                + weights[hasminorsRow * stride + a];
        }
    }
};

using WorkingDaysUtility = WorkingDaysUtilityImpl<fastchoice::simd_padding>;
