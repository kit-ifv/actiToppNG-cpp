#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 184> ServiceDaysUtilityPackedWeights{
    0.0f, -1.2172f, -2.179f, -3.0977f, -3.758f, -3.9756f, -5.3297f, -6.5684f, // 0 | BASE: 0
    0.0f, -0.1229f, -0.2866f, -0.4666f, -0.7686f, -0.9124f, -0.6603f, -1.3006f, // 1 | EMPLOYMENT: 0
    0.0f, 0.2107f, 0.4389f, 0.7064f, 0.7016f, 0.2978f, 0.6219f, 0.2101f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, -1.2521f, -2.0616f, -3.08f, -4.2393f, -4.6221f, -3.9789f, -11.4473f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, -0.0203f, -0.0528f, 0.1707f, 0.6319f, 0.9999f, 1.0719f, 1.2377f, // 10 | AGE: 2
    0.0f, 0.0688f, 0.3667f, 0.4437f, 0.8019f, 1.0698f, 1.1898f, 1.442f, // 11 | AGE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, -0.1962f, -0.2582f, -0.3219f, -0.2717f, -0.2423f, -0.3103f, -0.347f, // 15 | AREA: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | GENDER: 0
    0.0f, 0.074f, 0.1216f, 0.2155f, -0.0667f, -0.6287f, -0.5425f, -0.5573f, // 19 | GENDER: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | HASMINORS: 0
    0.0f, 0.2955f, 0.4345f, 0.7027f, 1.4051f, 2.4615f, 1.653f, 1.0888f, // 21 | HASMINORS: 1
    0.0f, 0.2413f, 0.4494f, 0.6039f, 0.6232f, 0.482f, 0.7116f, 0.7588f // 22 | CHILDREN_UNDER18_COUNT: 0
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
    static constexpr std::size_t GENDER_OFFSET = 18;
    static constexpr std::size_t GENDER_ROWS = 2;
    static constexpr std::size_t HASMINORS_OFFSET = 20;
    static constexpr std::size_t HASMINORS_ROWS = 2;
    static constexpr std::size_t CHILDREN_UNDER18_COUNT_OFFSET = 22;
    static constexpr std::size_t CHILDREN_UNDER18_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? ServiceDaysUtilitySimdWeights.data() : ServiceDaysUtilityPackedWeights.data();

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

        const float children_under18_countValue = static_cast<float>(household.numMinorsBelow18);


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[genderRow * stride + a]
                + weights[hasminorsRow * stride + a]
                + children_under18_countValue * weights[CHILDREN_UNDER18_COUNT_OFFSET * stride + a];
        }
    }
};

using ServiceDaysUtility = ServiceDaysUtilityImpl<fastchoice::simd_padding>;
