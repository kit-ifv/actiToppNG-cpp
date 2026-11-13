#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 234> WorkTimeBudgetUtilityPackedWeights{
    1.6917f, -0.3145f, 1.4785f, -0.3925f, 1.5406f, 1.3177f, 0.0f, 1.3474f, 3.7034f, // 0 | BASE: 0
    -4.1322f, -3.4684f, -2.3744f, -1.997f, -1.1243f, -0.8526f, 0.0f, 0.3177f, 0.4104f, // 1 | EMPLOYMENT: 0
    -1.0048f, -0.1724f, 0.321f, 0.5013f, 0.3681f, 0.0577f, 0.0f, -0.7687f, -1.218f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    -5.1228f, -4.0171f, -2.4069f, -2.1086f, -1.8661f, -0.9263f, 0.0f, -0.8894f, -1.1621f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    -1.7583f, -1.4337f, -0.5554f, -0.0131f, -0.2072f, -0.1949f, 0.0f, -0.4789f, -1.0637f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: 0
    -2.2042f, -1.8277f, -1.5836f, -0.9291f, -1.0425f, -0.5091f, 0.0f, 0.762f, 1.2577f, // 9 | AGE: 1
    -2.7129f, -1.8315f, -1.5112f, -0.9172f, -0.6534f, -0.1742f, 0.0f, 0.2809f, 0.5091f, // 10 | AGE: 2
    -2.2585f, -1.7146f, -1.5544f, -0.9391f, -0.7849f, -0.1869f, 0.0f, 0.0511f, 0.3553f, // 11 | AGE: 3
    -1.8666f, -1.4355f, -1.4254f, -0.5696f, -0.6941f, 0.0135f, 0.0f, 0.1023f, 0.2784f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | GENDER: 0
    -0.1487f, -0.2486f, -0.4255f, -0.1425f, -0.2656f, -0.1242f, 0.0f, 0.1727f, 0.5458f, // 16 | GENDER: 1
    20.0279f, 17.729f, 12.7148f, 14.2895f, 11.6515f, -0.0674f, 0.0f, 9.1882f, 7.2528f, // 17 | DAY_WORK_ACTIVITY_COUNT: 0
    16.594f, 16.9682f, 14.3076f, 13.3451f, 9.161f, 9.0156f, 0.0f, 7.1875f, 3.6982f, // 18 | DAY_WORK_ACTIVITY_COUNT: 1
    5.9771f, 6.9188f, 4.6474f, 5.5677f, 3.5086f, 1.3145f, 0.0f, -2.2518f, -3.8389f, // 19 | DAY_WORK_ACTIVITY_COUNT: 2
    1.7452f, 2.9442f, 1.2165f, 2.5104f, 0.3374f, 0.3853f, 0.0f, -1.6536f, -5.1337f, // 20 | DAY_WORK_ACTIVITY_COUNT: 3
    0.3102f, 1.3567f, -0.094f, 1.8641f, 0.1542f, 0.132f, 0.0f, 0.4347f, -2.4324f, // 21 | DAY_WORK_ACTIVITY_COUNT: 4
    1.0982f, 1.6344f, -0.6928f, 1.5049f, 0.0584f, -0.0217f, 0.0f, 0.3006f, -0.9668f, // 22 | DAY_WORK_ACTIVITY_COUNT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | DAY_WORK_ACTIVITY_COUNT: 6
    0.028f, 0.0574f, 0.0212f, 0.0189f, -0.00773f, -0.0169f, 0.0f, -0.0695f, -0.1441f, // 24 | WEEK_WORK_ACTIVITY_COUNT: 0
    0.5101f, 0.4112f, 0.2866f, 0.2611f, 0.1705f, -0.0178f, 0.0f, 0.1176f, 0.0589f // 25 | WEEK_EDUCATION_ACTIVITY_COUNT: 0
};


inline constexpr auto WorkTimeBudgetUtilitySimdWeights = fastchoice::pad_weights<16, 9>(WorkTimeBudgetUtilityPackedWeights);

template<bool Padded>
struct WorkTimeBudgetUtilityImpl {
    static constexpr std::size_t alternative_count = 9;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 26;
    static constexpr std::size_t category_count = 4;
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
    static constexpr std::size_t DAY_WORK_ACTIVITY_COUNT_OFFSET = 17;
    static constexpr std::size_t DAY_WORK_ACTIVITY_COUNT_ROWS = 7;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_OFFSET = 24;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_EDUCATION_ACTIVITY_COUNT_OFFSET = 25;
    static constexpr std::size_t WEEK_EDUCATION_ACTIVITY_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? WorkTimeBudgetUtilitySimdWeights.data() : WorkTimeBudgetUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex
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

        const auto day_work_activity_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countActivitiesCategory(dayIndex, ActivityType::WORK));
        assert(day_work_activity_countCategoryIndex < DAY_WORK_ACTIVITY_COUNT_ROWS);
        const auto day_work_activity_countRow = DAY_WORK_ACTIVITY_COUNT_OFFSET + day_work_activity_countCategoryIndex;

        const float week_work_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::WORK));

        const float week_education_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::EDUCATION));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[genderRow * stride + a]
                + weights[day_work_activity_countRow * stride + a]
                + week_work_activity_countValue * weights[WEEK_WORK_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_education_activity_countValue * weights[WEEK_EDUCATION_ACTIVITY_COUNT_OFFSET * stride + a];
        }
    }
};

using WorkTimeBudgetUtility = WorkTimeBudgetUtilityImpl<fastchoice::simd_padding>;
