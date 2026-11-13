#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

#include <array>

inline constexpr std::array<float, 176> ImmobileDaysUtilityPackedWeights{
    0.0f, 3.5739f, 7.632f, 11.8825f, 15.1575f, 18.9161f, 22.0357f, 21.1712f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, -0.3249f, -0.7489f, -1.1891f, -1.5659f, -1.4267f, -2.4041f, -8.8502f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, -0.3439f, -0.6659f, -1.1118f, -1.4033f, -1.5383f, -2.0068f, -14.6527f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: 0
    0.0f, 0.3145f, 0.3366f, 0.8478f, 0.8321f, 1.5662f, 0.6195f, -9.3926f, // 9 | AGE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | GENDER: 0
    0.0f, -0.276f, -0.409f, -0.2338f, -0.1296f, -0.1758f, -0.2178f, 12.4611f, // 16 | GENDER: 1
    0.0f, -0.1346f, -0.2981f, -0.5397f, -0.4287f, -0.7466f, -1.0575f, -0.4333f, // 17 | CHILDREN_UNDER18_COUNT: 0
    0.0f, -0.3952f, -1.075f, -2.0793f, -2.9798f, -4.6381f, -5.9946f, -12.3041f, // 18 | DAYS_WORK: 0
    0.0f, -0.3244f, -0.9637f, -1.8096f, -2.8184f, -4.4475f, -6.6534f, -25.2436f, // 19 | DAYS_SHOPPING: 0
    0.0f, -0.5973f, -1.197f, -1.9709f, -2.791f, -4.1593f, -5.9283f, -25.179f, // 20 | DAYS_LEISURE: 0
    0.0f, -0.2284f, -0.7947f, -1.8776f, -2.643f, -4.1567f, -6.0716f, -13.9196f // 21 | DAYS_EDUCATION: 0
};


inline constexpr auto ImmobileDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(ImmobileDaysUtilityPackedWeights);

template<bool Padded>
struct ImmobileDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 22;
    static constexpr std::size_t category_count = 3;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t GENDER_OFFSET = 15;
    static constexpr std::size_t GENDER_ROWS = 2;
    static constexpr std::size_t CHILDREN_UNDER18_COUNT_OFFSET = 17;
    static constexpr std::size_t CHILDREN_UNDER18_COUNT_ROWS = 1;
    static constexpr std::size_t DAYS_WORK_OFFSET = 18;
    static constexpr std::size_t DAYS_WORK_ROWS = 1;
    static constexpr std::size_t DAYS_SHOPPING_OFFSET = 19;
    static constexpr std::size_t DAYS_SHOPPING_ROWS = 1;
    static constexpr std::size_t DAYS_LEISURE_OFFSET = 20;
    static constexpr std::size_t DAYS_LEISURE_ROWS = 1;
    static constexpr std::size_t DAYS_EDUCATION_OFFSET = 21;
    static constexpr std::size_t DAYS_EDUCATION_ROWS = 1;
    const float* __restrict weights =
        Padded ? ImmobileDaysUtilitySimdWeights.data() : ImmobileDaysUtilityPackedWeights.data();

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

        const auto genderCategoryIndex = person.gender == Gender::MALE;
        assert(genderCategoryIndex < GENDER_ROWS);
        const auto genderRow = GENDER_OFFSET + genderCategoryIndex;

        const float children_under18_countValue = static_cast<float>(household.numMinorsBelow18);

        const float days_workValue = static_cast<float>(weekRoutine.amountOfWorkingDays);

        const float days_shoppingValue = static_cast<float>(weekRoutine.amountOfShoppingDays);

        const float days_leisureValue = static_cast<float>(weekRoutine.amountOfLeisureDays);

        const float days_educationValue = static_cast<float>(weekRoutine.amountOfEducationDays);


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[genderRow * stride + a]
                + children_under18_countValue * weights[CHILDREN_UNDER18_COUNT_OFFSET * stride + a]
                + days_workValue * weights[DAYS_WORK_OFFSET * stride + a]
                + days_shoppingValue * weights[DAYS_SHOPPING_OFFSET * stride + a]
                + days_leisureValue * weights[DAYS_LEISURE_OFFSET * stride + a]
                + days_educationValue * weights[DAYS_EDUCATION_OFFSET * stride + a];
        }
    }
};

using ImmobileDaysUtility = ImmobileDaysUtilityImpl<fastchoice::simd_padding>;
