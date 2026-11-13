#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 138> ActivityAmountUtilityPackedWeights{
    0.0f, 0.3956f, -0.9043f, -2.5651f, -3.7358f, -4.6359f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.4052f, 0.679f, 0.8759f, 0.9369f, 0.9776f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.2121f, 0.1893f, 0.9468f, 0.5735f, 0.3049f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.3082f, 0.2746f, 0.2732f, 0.3443f, 0.5584f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.4286f, 1.1473f, 1.6813f, 1.8968f, 2.0686f, // 10 | AGE: 2
    0.0f, 0.535f, 1.1567f, 1.7647f, 1.7846f, 1.8213f, // 11 | AGE: 3
    0.0f, 0.3188f, 0.6968f, 1.1197f, 1.0495f, 1.4204f, // 12 | AGE: 4
    0.0f, 0.3318f, 0.6427f, 0.8423f, 0.5129f, 0.4929f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AREA: 0
    0.0f, -0.5865f, -0.6093f, -1.005f, -0.3769f, -0.0415f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | HASMINORS: 0
    0.0f, 0.1804f, 0.5053f, 0.6865f, 0.687f, 0.7003f, // 19 | HASMINORS: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | COMMUTE_DISTANCE: 0
    0.0f, 0.2628f, 0.3914f, 0.4109f, 0.2829f, 0.2037f, // 21 | COMMUTE_DISTANCE: 1
    0.0f, -0.1666f, -0.4316f, -0.4089f, -0.3099f, -0.1946f // 22 | COMMUTE_DISTANCE: 2
};


inline constexpr auto ActivityAmountUtilitySimdWeights = fastchoice::pad_weights<8, 6>(ActivityAmountUtilityPackedWeights);

template<bool Padded>
struct ActivityAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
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
    static constexpr std::size_t COMMUTE_DISTANCE_OFFSET = 20;
    static constexpr std::size_t COMMUTE_DISTANCE_ROWS = 3;
    const float* __restrict weights =
        Padded ? ActivityAmountUtilitySimdWeights.data() : ActivityAmountUtilityPackedWeights.data();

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

        const auto hasminorsCategoryIndex = household.numMinorsUpTo10 > 0;
        assert(hasminorsCategoryIndex < HASMINORS_ROWS);
        const auto hasminorsRow = HASMINORS_OFFSET + hasminorsCategoryIndex;

        const auto commute_distanceCategoryIndex = static_cast<std::size_t>(person.commute_distance_category);
        assert(commute_distanceCategoryIndex < COMMUTE_DISTANCE_ROWS);
        const auto commute_distanceRow = COMMUTE_DISTANCE_OFFSET + commute_distanceCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[hasminorsRow * stride + a]
                + weights[commute_distanceRow * stride + a];
        }
    }
};

using ActivityAmountUtility = ActivityAmountUtilityImpl<fastchoice::simd_padding>;
