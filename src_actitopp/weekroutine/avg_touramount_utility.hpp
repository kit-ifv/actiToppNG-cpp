#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 100> TourAmountUtilityPackedWeights{
    0.0f, -0.2683f, -2.9111f, -5.1338f, // 0 | BASE: 0
    0.0f, -0.4042f, -1.399f, -1.7418f, // 1 | EMPLOYMENT: 0
    0.0f, 0.4274f, 0.3747f, -0.3285f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.1331f, -0.9105f, -2.2448f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.1219f, 1.0101f, 1.5401f, // 10 | AGE: 2
    0.0f, 0.3386f, 1.453f, 2.1f, // 11 | AGE: 3
    0.0f, 0.1542f, 0.9634f, 1.4808f, // 12 | AGE: 4
    0.0f, 0.2268f, 0.7962f, 0.8747f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, -0.1595f, -0.5179f, -0.4314f, // 15 | AREA: 0
    0.0f, -0.438f, -0.5972f, -0.4502f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, 0.0f, 0.0f, 0.0f, // 18 | GENDER: 0
    0.0f, 0.191f, 0.435f, -0.0365f, // 19 | GENDER: 1
    0.0f, 0.0f, 0.0f, 0.0f, // 20 | HASMINORS: 0
    0.0f, 0.3813f, 0.9318f, 0.7007f, // 21 | HASMINORS: 1
    0.0f, 0.0f, 0.0f, 0.0f, // 22 | COMMUTE_DISTANCE: 0
    0.0f, 0.5536f, 0.5824f, 0.6899f, // 23 | COMMUTE_DISTANCE: 1
    0.0f, -0.4031f, -0.9523f, -10.7277f // 24 | COMMUTE_DISTANCE: 2
};


inline constexpr auto TourAmountUtilitySimdWeights = fastchoice::pad_weights<4, 4>(TourAmountUtilityPackedWeights);

template<bool Padded>
struct TourAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 4;
    static constexpr std::size_t padded_alternative_count = 4;
    static constexpr std::size_t row_count = 25;
    static constexpr std::size_t category_count = 6;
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
    static constexpr std::size_t COMMUTE_DISTANCE_OFFSET = 22;
    static constexpr std::size_t COMMUTE_DISTANCE_ROWS = 3;
    const float* __restrict weights =
        Padded ? TourAmountUtilitySimdWeights.data() : TourAmountUtilityPackedWeights.data();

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

        const auto commute_distanceCategoryIndex = static_cast<std::size_t>(person.commute_distance_category);
        assert(commute_distanceCategoryIndex < COMMUTE_DISTANCE_ROWS);
        const auto commute_distanceRow = COMMUTE_DISTANCE_OFFSET + commute_distanceCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[genderRow * stride + a]
                + weights[hasminorsRow * stride + a]
                + weights[commute_distanceRow * stride + a];
        }
    }
};

using TourAmountUtility = TourAmountUtilityImpl<fastchoice::simd_padding>;
