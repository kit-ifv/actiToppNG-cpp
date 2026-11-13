#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 144> EducationTimeBudgetUtilityPackedWeights{
    7.3308f, 1.2732f, -0.6735f, 0.0f, -0.1449f, 1.709f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    -1.1582f, -0.0487f, -0.0811f, 0.0f, 1.2008f, 2.748f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    -3.0926f, -1.2461f, -0.4415f, 0.0f, -0.0963f, -0.752f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | DAY_EDUCATION_ACTIVITY_COUNT: 0
    6.7131f, 10.0972f, -0.9664f, 0.0f, -1.5017f, 4.4675f, // 16 | DAY_EDUCATION_ACTIVITY_COUNT: 1
    -0.1972f, 3.9357f, 3.9599f, 0.0f, -1.1565f, -14.3348f, // 17 | DAY_EDUCATION_ACTIVITY_COUNT: 2
    -4.767f, 0.2901f, 1.7891f, 0.0f, -1.642f, -3.9791f, // 18 | DAY_EDUCATION_ACTIVITY_COUNT: 3
    -5.3585f, -2.6143f, -0.1693f, 0.0f, -0.7661f, -2.2662f, // 19 | DAY_EDUCATION_ACTIVITY_COUNT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | DAY_EDUCATION_ACTIVITY_COUNT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | DAY_EDUCATION_ACTIVITY_COUNT: 6
    0.2824f, 0.2963f, 0.1956f, 0.0f, 0.00873f, -0.4791f, // 22 | WEEK_WORK_ACTIVITY_COUNT: 0
    -1.1222f, -0.2518f, -0.0807f, 0.0f, 0.1256f, 0.0202f // 23 | WEEK_EDUCATION_ACTIVITY_COUNT: 0
};


inline constexpr auto EducationTimeBudgetUtilitySimdWeights = fastchoice::pad_weights<8, 6>(EducationTimeBudgetUtilityPackedWeights);

template<bool Padded>
struct EducationTimeBudgetUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 24;
    static constexpr std::size_t category_count = 3;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t DAY_EDUCATION_ACTIVITY_COUNT_OFFSET = 15;
    static constexpr std::size_t DAY_EDUCATION_ACTIVITY_COUNT_ROWS = 7;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_OFFSET = 22;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_EDUCATION_ACTIVITY_COUNT_OFFSET = 23;
    static constexpr std::size_t WEEK_EDUCATION_ACTIVITY_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? EducationTimeBudgetUtilitySimdWeights.data() : EducationTimeBudgetUtilityPackedWeights.data();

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

        const auto day_education_activity_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countActivitiesCategory(dayIndex, ActivityType::EDUCATION));
        assert(day_education_activity_countCategoryIndex < DAY_EDUCATION_ACTIVITY_COUNT_ROWS);
        const auto day_education_activity_countRow = DAY_EDUCATION_ACTIVITY_COUNT_OFFSET + day_education_activity_countCategoryIndex;

        const float week_work_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::WORK));

        const float week_education_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::EDUCATION));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[day_education_activity_countRow * stride + a]
                + week_work_activity_countValue * weights[WEEK_WORK_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_education_activity_countValue * weights[WEEK_EDUCATION_ACTIVITY_COUNT_OFFSET * stride + a];
        }
    }
};

using EducationTimeBudgetUtility = EducationTimeBudgetUtilityImpl<fastchoice::simd_padding>;
