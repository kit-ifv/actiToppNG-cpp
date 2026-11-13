#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 126> LeisureTimeBudgetUtilityPackedWeights{
    1.0576f, 0.1193f, -0.1239f, 0.0f, -1.5743f, -3.1398f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.1009f, 0.0133f, 0.0311f, 0.0f, 0.05f, -0.3829f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | COMMUTE_DISTANCE: 0
    -0.4133f, -0.2179f, -0.239f, 0.0f, -0.0422f, -0.2943f, // 9 | COMMUTE_DISTANCE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | COMMUTE_DISTANCE: 2
    3.2007f, 3.0153f, 1.7189f, 0.0f, 0.6724f, 2.9839f, // 11 | DAY_LEISURE_ACTIVITY_COUNT: 0
    1.0523f, 1.9184f, 1.335f, 0.0f, -1.0757f, 0.7981f, // 12 | DAY_LEISURE_ACTIVITY_COUNT: 1
    -0.2179f, 1.0253f, 0.8949f, 0.0f, -1.0992f, -0.204f, // 13 | DAY_LEISURE_ACTIVITY_COUNT: 2
    -0.9268f, 0.2947f, 0.5184f, 0.0f, -0.7921f, -0.3433f, // 14 | DAY_LEISURE_ACTIVITY_COUNT: 3
    -1.0579f, -0.2229f, 0.0611f, 0.0f, -0.2934f, -0.5545f, // 15 | DAY_LEISURE_ACTIVITY_COUNT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | DAY_LEISURE_ACTIVITY_COUNT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | DAY_LEISURE_ACTIVITY_COUNT: 6
    0.0143f, 0.0122f, 0.0129f, 0.0f, -0.0263f, -0.1197f, // 18 | WEEK_WORK_ACTIVITY_COUNT: 0
    0.1308f, 0.0821f, 0.0409f, 0.0f, -0.0629f, -0.0863f, // 19 | WEEK_SHOPPING_ACTIVITY_COUNT: 0
    -0.7111f, -0.3675f, -0.1611f, 0.0f, 0.1213f, 0.2145f // 20 | WEEK_LEISURE_ACTIVITY_COUNT: 0
};


inline constexpr auto LeisureTimeBudgetUtilitySimdWeights = fastchoice::pad_weights<8, 6>(LeisureTimeBudgetUtilityPackedWeights);

template<bool Padded>
struct LeisureTimeBudgetUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 21;
    static constexpr std::size_t category_count = 3;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t COMMUTE_DISTANCE_OFFSET = 8;
    static constexpr std::size_t COMMUTE_DISTANCE_ROWS = 3;
    static constexpr std::size_t DAY_LEISURE_ACTIVITY_COUNT_OFFSET = 11;
    static constexpr std::size_t DAY_LEISURE_ACTIVITY_COUNT_ROWS = 7;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_OFFSET = 18;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_SHOPPING_ACTIVITY_COUNT_OFFSET = 19;
    static constexpr std::size_t WEEK_SHOPPING_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_LEISURE_ACTIVITY_COUNT_OFFSET = 20;
    static constexpr std::size_t WEEK_LEISURE_ACTIVITY_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? LeisureTimeBudgetUtilitySimdWeights.data() : LeisureTimeBudgetUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto commute_distanceCategoryIndex = static_cast<std::size_t>(person.commute_distance_category);
        assert(commute_distanceCategoryIndex < COMMUTE_DISTANCE_ROWS);
        const auto commute_distanceRow = COMMUTE_DISTANCE_OFFSET + commute_distanceCategoryIndex;

        const auto day_leisure_activity_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countActivitiesCategory(dayIndex, ActivityType::LEISURE));
        assert(day_leisure_activity_countCategoryIndex < DAY_LEISURE_ACTIVITY_COUNT_ROWS);
        const auto day_leisure_activity_countRow = DAY_LEISURE_ACTIVITY_COUNT_OFFSET + day_leisure_activity_countCategoryIndex;

        const float week_work_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::WORK));

        const float week_shopping_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::SHOPPING));

        const float week_leisure_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::LEISURE));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[commute_distanceRow * stride + a]
                + weights[day_leisure_activity_countRow * stride + a]
                + week_work_activity_countValue * weights[WEEK_WORK_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_shopping_activity_countValue * weights[WEEK_SHOPPING_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_leisure_activity_countValue * weights[WEEK_LEISURE_ACTIVITY_COUNT_OFFSET * stride + a];
        }
    }
};

using LeisureTimeBudgetUtility = LeisureTimeBudgetUtilityImpl<fastchoice::simd_padding>;
