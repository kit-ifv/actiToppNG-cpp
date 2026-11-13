#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 90> ShoppingTimeBudgetUtilityPackedWeights{
    0.0826f, -0.311f, 0.0f, -0.5612f, -0.3159f, // 0 | BASE: 0
    0.28f, 0.1946f, 0.0f, -0.2313f, -0.4267f, // 1 | EMPLOYMENT: 0
    -0.0544f, 0.1101f, 0.0f, -0.1265f, -0.3545f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.5929f, 0.2652f, 0.0f, -0.3019f, -0.7126f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    1.5346f, 0.9219f, 0.0f, -0.8605f, -1.295f, // 8 | DAY_SHOPPING_ACTIVITY_COUNT: 0
    0.5645f, 0.6691f, 0.0f, -0.4907f, -1.2527f, // 9 | DAY_SHOPPING_ACTIVITY_COUNT: 1
    -0.0589f, 0.2181f, 0.0f, -0.4661f, -0.9871f, // 10 | DAY_SHOPPING_ACTIVITY_COUNT: 2
    -0.1618f, 0.1537f, 0.0f, -0.1199f, -0.5124f, // 11 | DAY_SHOPPING_ACTIVITY_COUNT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | DAY_SHOPPING_ACTIVITY_COUNT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | DAY_SHOPPING_ACTIVITY_COUNT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | DAY_SHOPPING_ACTIVITY_COUNT: 6
    0.0619f, 0.0342f, 0.0f, -0.0342f, -0.0597f, // 15 | WEEK_WORK_ACTIVITY_COUNT: 0
    -0.5868f, -0.186f, 0.0f, 0.0769f, 0.1253f, // 16 | WEEK_SHOPPING_ACTIVITY_COUNT: 0
    0.0566f, 0.0127f, 0.0f, -0.0107f, -0.0474f // 17 | WEEK_LEISURE_ACTIVITY_COUNT: 0
};


inline constexpr auto ShoppingTimeBudgetUtilitySimdWeights = fastchoice::pad_weights<8, 5>(ShoppingTimeBudgetUtilityPackedWeights);

template<bool Padded>
struct ShoppingTimeBudgetUtilityImpl {
    static constexpr std::size_t alternative_count = 5;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 18;
    static constexpr std::size_t category_count = 2;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t DAY_SHOPPING_ACTIVITY_COUNT_OFFSET = 8;
    static constexpr std::size_t DAY_SHOPPING_ACTIVITY_COUNT_ROWS = 7;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_OFFSET = 15;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_SHOPPING_ACTIVITY_COUNT_OFFSET = 16;
    static constexpr std::size_t WEEK_SHOPPING_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_LEISURE_ACTIVITY_COUNT_OFFSET = 17;
    static constexpr std::size_t WEEK_LEISURE_ACTIVITY_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? ShoppingTimeBudgetUtilitySimdWeights.data() : ShoppingTimeBudgetUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto day_shopping_activity_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countActivitiesCategory(dayIndex, ActivityType::SHOPPING));
        assert(day_shopping_activity_countCategoryIndex < DAY_SHOPPING_ACTIVITY_COUNT_ROWS);
        const auto day_shopping_activity_countRow = DAY_SHOPPING_ACTIVITY_COUNT_OFFSET + day_shopping_activity_countCategoryIndex;

        const float week_work_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::WORK));

        const float week_shopping_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::SHOPPING));

        const float week_leisure_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::LEISURE));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[day_shopping_activity_countRow * stride + a]
                + week_work_activity_countValue * weights[WEEK_WORK_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_shopping_activity_countValue * weights[WEEK_SHOPPING_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_leisure_activity_countValue * weights[WEEK_LEISURE_ACTIVITY_COUNT_OFFSET * stride + a];
        }
    }
};

using ShoppingTimeBudgetUtility = ShoppingTimeBudgetUtilityImpl<fastchoice::simd_padding>;
