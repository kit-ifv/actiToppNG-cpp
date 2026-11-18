#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"

#include <array>

inline constexpr std::array<float, 180> MainActivityUtilityPackedWeights{
    -0.5374f, 1.9943f, 3.3805f, 2.0037f, 0.0f, -2.0857f, // 0 | BASE: 0
    0.6741f, -0.0312f, 3.93E-4f, 0.0729f, 0.0f, -0.1152f, // 1 | EMPLOYMENT: 0
    0.752f, -0.015f, 0.0385f, -0.039f, 0.0f, -0.2732f, // 2 | EMPLOYMENT: 1
    0.1923f, -0.0105f, -0.00451f, 0.055f, 0.0f, 0.2275f, // 3 | EMPLOYMENT: 2
    0.6364f, 0.1044f, -0.0696f, 0.2911f, 0.0f, 1.0611f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.3334f, 0.028f, -0.1266f, 0.1582f, 0.0f, 0.573f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0157f, 0.0319f, 0.0364f, -0.1479f, 0.0f, -0.00777f, // 8 | CHILDREN_UNDER18_COUNT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 0
    0.2455f, 0.1002f, -0.0684f, 0.0244f, 0.0f, 0.2964f, // 10 | DAY: 1
    0.2724f, 0.2222f, -0.0216f, 0.1071f, 0.0f, 0.1432f, // 11 | DAY: 2
    0.3519f, 0.317f, 0.1976f, 0.2112f, 0.0f, 0.1816f, // 12 | DAY: 3
    -0.0849f, 0.3957f, 0.2751f, 0.2118f, 0.0f, -0.1789f, // 13 | DAY: 4
    -4.2897f, 0.1398f, -0.4959f, -1.0866f, 0.0f, -6.5275f, // 14 | DAY: 5
    -6.0544f, -0.3538f, -3.4272f, -1.8189f, 0.0f, -8.4008f, // 15 | DAY: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | WORK_DAY_COUNT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | WORK_DAY_COUNT: 1
    -0.3172f, 0.00941f, 0.0477f, -0.1548f, 0.0f, -0.3606f, // 18 | WORK_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | WORK_DAY_COUNT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | EDUCATION_DAY_COUNT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | EDUCATION_DAY_COUNT: 1
    0.5653f, -0.0548f, 0.0109f, -0.3484f, 0.0f, -0.2815f, // 22 | EDUCATION_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | EDUCATION_DAY_COUNT: 3
    1.1204f, -0.1783f, -0.2604f, -0.2783f, 0.0f, 0.3398f, // 24 | DAYS_WORK: 0
    0.0311f, -0.0126f, -0.0602f, 0.599f, 0.0f, -0.00406f, // 25 | DAYS_TRANSPORT: 0
    -0.00111f, -0.0681f, 0.2289f, -0.2012f, 0.0f, -0.00581f, // 26 | DAYS_SHOPPING: 0
    0.0258f, 0.3393f, -0.2464f, -0.2315f, 0.0f, 0.0524f, // 27 | DAYS_LEISURE: 0
    0.116f, -0.2711f, -0.3485f, -0.2864f, 0.0f, 1.555f, // 28 | DAYS_EDUCATION: 0
    -1.0048f, -1.155f, -1.2861f, -1.4004f, 0.0f, -0.8921f // 29 | DAYS_IMMOBILE: 0
};


inline constexpr auto MainActivityUtilitySimdWeights = fastchoice::pad_weights<8, 6>(MainActivityUtilityPackedWeights);

template<bool Padded>
struct MainActivityUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 30;
    static constexpr std::size_t category_count = 4;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t CHILDREN_UNDER18_COUNT_OFFSET = 8;
    static constexpr std::size_t CHILDREN_UNDER18_COUNT_ROWS = 1;
    static constexpr std::size_t DAY_OFFSET = 9;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t WORK_DAY_COUNT_OFFSET = 16;
    static constexpr std::size_t WORK_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t EDUCATION_DAY_COUNT_OFFSET = 20;
    static constexpr std::size_t EDUCATION_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t DAYS_WORK_OFFSET = 24;
    static constexpr std::size_t DAYS_WORK_ROWS = 1;
    static constexpr std::size_t DAYS_TRANSPORT_OFFSET = 25;
    static constexpr std::size_t DAYS_TRANSPORT_ROWS = 1;
    static constexpr std::size_t DAYS_SHOPPING_OFFSET = 26;
    static constexpr std::size_t DAYS_SHOPPING_ROWS = 1;
    static constexpr std::size_t DAYS_LEISURE_OFFSET = 27;
    static constexpr std::size_t DAYS_LEISURE_ROWS = 1;
    static constexpr std::size_t DAYS_EDUCATION_OFFSET = 28;
    static constexpr std::size_t DAYS_EDUCATION_ROWS = 1;
    static constexpr std::size_t DAYS_IMMOBILE_OFFSET = 29;
    static constexpr std::size_t DAYS_IMMOBILE_ROWS = 1;
    const float* __restrict weights =
        Padded ? MainActivityUtilitySimdWeights.data() : MainActivityUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine,
        const mobility::MobilityDraft &mobilityDraft,
        const mobility::DayDraft& day
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const float children_under18_countValue = static_cast<float>(household.numMinorsBelow18);

        const auto dayCategoryIndex = static_cast<std::size_t>(day.index);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto work_day_countCategoryIndex = static_cast<std::size_t>(mobilityDraft.tracker.countDaysCategory(ActivityType::WORK));
        assert(work_day_countCategoryIndex < WORK_DAY_COUNT_ROWS);
        const auto work_day_countRow = WORK_DAY_COUNT_OFFSET + work_day_countCategoryIndex;

        const auto education_day_countCategoryIndex = static_cast<std::size_t>(mobilityDraft.tracker.countDaysCategory(ActivityType::EDUCATION));
        assert(education_day_countCategoryIndex < EDUCATION_DAY_COUNT_ROWS);
        const auto education_day_countRow = EDUCATION_DAY_COUNT_OFFSET + education_day_countCategoryIndex;

        const float days_workValue = static_cast<float>(weekRoutine.amountOfWorkingDays);

        const float days_transportValue = static_cast<float>(weekRoutine.amountOfServiceDays);

        const float days_shoppingValue = static_cast<float>(weekRoutine.amountOfShoppingDays);

        const float days_leisureValue = static_cast<float>(weekRoutine.amountOfLeisureDays);

        const float days_educationValue = static_cast<float>(weekRoutine.amountOfEducationDays);

        const float days_immobileValue = static_cast<float>(weekRoutine.amountOfImmobileDays);


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + children_under18_countValue * weights[CHILDREN_UNDER18_COUNT_OFFSET * stride + a]
                + weights[dayRow * stride + a]
                + weights[work_day_countRow * stride + a]
                + weights[education_day_countRow * stride + a]
                + days_workValue * weights[DAYS_WORK_OFFSET * stride + a]
                + days_transportValue * weights[DAYS_TRANSPORT_OFFSET * stride + a]
                + days_shoppingValue * weights[DAYS_SHOPPING_OFFSET * stride + a]
                + days_leisureValue * weights[DAYS_LEISURE_OFFSET * stride + a]
                + days_educationValue * weights[DAYS_EDUCATION_OFFSET * stride + a]
                + days_immobileValue * weights[DAYS_IMMOBILE_OFFSET * stride + a];
        }

        if (day.index < 5) { // Monday–Friday
            if (person.isAnywayEmployed())
                out[static_cast<std::size_t>(ActivityType::WORK)] *= 1.3f;

            if (person.isInEducation())
                out[static_cast<std::size_t>(ActivityType::EDUCATION)] *= 1.3f;
        }
    }
};

using MainActivityUtility = MainActivityUtilityImpl<fastchoice::simd_padding>;
