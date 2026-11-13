#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 168> ShoppingDaysUtilityPackedWeights{
    0.0f, 0.9053f, 1.6032f, 1.8425f, 1.8553f, 1.662f, 0.9768f, -0.5037f, // 0 | BASE: 0
    0.0f, 0.0556f, 0.0908f, -0.0876f, -0.2713f, -0.3127f, -0.4578f, -0.2544f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0556f, 0.0908f, -0.0876f, -0.2713f, -0.3127f, -0.4578f, -0.2544f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, -0.1432f, -0.7189f, -0.9395f, -1.0351f, -1.2987f, -2.738f, -0.9605f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, -0.0939f, -0.4189f, -0.8263f, -1.0863f, -1.2827f, -1.5374f, -1.0175f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, -0.2341f, -0.7975f, -1.3385f, -1.6907f, -3.1522f, -3.3079f, -11.3719f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.1679f, 0.1636f, 0.2795f, 0.3847f, 0.4411f, 0.4446f, 0.6513f, // 15 | AREA: 0
    0.0f, -0.3859f, -0.3414f, -0.4664f, -0.6626f, -0.648f, -0.8533f, -0.8707f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, -0.0943f, -0.2019f, -0.2749f, -0.3279f, -0.3836f, -0.435f, -0.4274f, // 18 | DAYS_WORK: 0
    0.0f, 0.0807f, 0.095f, 0.1456f, 0.1704f, 0.1608f, 0.1825f, 0.1052f, // 19 | DAYS_LEISURE: 0
    0.0f, -0.2162f, -0.3122f, -0.4017f, -0.5432f, -0.5795f, -0.5509f, -0.5946f // 20 | DAYS_EDUCATION: 0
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
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t AREA_ROWS = 3;
    static constexpr std::size_t DAYS_WORK_OFFSET = 18;
    static constexpr std::size_t DAYS_WORK_ROWS = 1;
    static constexpr std::size_t DAYS_LEISURE_OFFSET = 19;
    static constexpr std::size_t DAYS_LEISURE_ROWS = 1;
    static constexpr std::size_t DAYS_EDUCATION_OFFSET = 20;
    static constexpr std::size_t DAYS_EDUCATION_ROWS = 1;
    const float* __restrict weights =
        Padded ? ShoppingDaysUtilitySimdWeights.data() : ShoppingDaysUtilityPackedWeights.data();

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

        const float days_workValue = static_cast<float>(weekRoutine.amountOfWorkingDays);

        const float days_leisureValue = static_cast<float>(weekRoutine.amountOfLeisureDays);

        const float days_educationValue = static_cast<float>(weekRoutine.amountOfEducationDays);


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + days_workValue * weights[DAYS_WORK_OFFSET * stride + a]
                + days_leisureValue * weights[DAYS_LEISURE_OFFSET * stride + a]
                + days_educationValue * weights[DAYS_EDUCATION_OFFSET * stride + a];
        }
    }
};

using ShoppingDaysUtility = ShoppingDaysUtilityImpl<fastchoice::simd_padding>;
