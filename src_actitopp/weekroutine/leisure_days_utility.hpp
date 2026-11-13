#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 168> LeisureDaysUtilityPackedWeights{
    0.0f, 0.7714f, 1.005f, 1.3068f, 1.3841f, 1.2402f, 1.0663f, 0.9369f, // 0 | BASE: 0
    0.0f, -0.1966f, -0.0281f, -0.212f, -0.248f, -0.3081f, -0.4165f, -0.5151f, // 1 | EMPLOYMENT: 0
    0.0f, -0.1966f, -0.0281f, -0.212f, -0.248f, -0.3081f, -0.4165f, -0.5151f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, -0.2525f, 0.0364f, -0.0352f, -0.1466f, 0.0997f, 0.0254f, -0.5478f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: 4
    0.0f, 0.0147f, 0.1588f, 0.1633f, 0.2794f, 0.3593f, 0.4184f, 0.4617f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AREA: 0
    0.0f, -0.3753f, -0.4818f, -0.5532f, -0.8125f, -1.0029f, -1.3017f, -0.9691f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | HASMINORS: 0
    0.0f, 0.213f, 0.364f, 0.3833f, 0.3782f, 0.2191f, 0.1361f, -0.0764f, // 19 | HASMINORS: 1
    0.0f, -0.0057f, -0.0381f, -0.0663f, -0.1161f, -0.1402f, -0.1811f, -0.2329f // 20 | DAYS_WORK: 0
};


inline constexpr auto LeisureDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(LeisureDaysUtilityPackedWeights);

template<bool Padded>
struct LeisureDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 21;
    static constexpr std::size_t category_count = 4;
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
    static constexpr std::size_t DAYS_WORK_OFFSET = 20;
    static constexpr std::size_t DAYS_WORK_ROWS = 1;
    const float* __restrict weights =
        Padded ? LeisureDaysUtilitySimdWeights.data() : LeisureDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine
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

        const float days_workValue = static_cast<float>(weekRoutine.amountOfWorkingDays);


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[hasminorsRow * stride + a]
                + days_workValue * weights[DAYS_WORK_OFFSET * stride + a];
        }
    }
};

using LeisureDaysUtility = LeisureDaysUtilityImpl<fastchoice::simd_padding>;
