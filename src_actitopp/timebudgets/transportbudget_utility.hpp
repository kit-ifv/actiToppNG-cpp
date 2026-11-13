#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 72> TransportTimeBudgetUtilityPackedWeights{
    0.0f, -1.2365f, -1.7208f, -1.6474f, // 0 | BASE: 0
    0.0f, -0.2497f, -0.1934f, -0.6205f, // 1 | EMPLOYMENT: 0
    0.0f, -0.1264f, -0.0707f, -0.5268f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, -0.7904f, -0.5535f, -0.5862f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, -0.4481f, -0.3096f, -0.8365f, // 8 | DAY_TRANSPORT_ACTIVITY_COUNT: 0
    0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY_TRANSPORT_ACTIVITY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY_TRANSPORT_ACTIVITY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY_TRANSPORT_ACTIVITY_COUNT: 3
    0.0f, 0.0f, 0.0f, 0.0f, // 12 | DAY_TRANSPORT_ACTIVITY_COUNT: 4
    0.0f, 0.0f, 0.0f, 0.0f, // 13 | DAY_TRANSPORT_ACTIVITY_COUNT: 5
    0.0f, 0.0f, 0.0f, 0.0f, // 14 | DAY_TRANSPORT_ACTIVITY_COUNT: 6
    0.0f, -0.0387f, -0.0611f, -0.057f, // 15 | WEEK_WORK_ACTIVITY_COUNT: 0
    0.0f, 0.2417f, 0.3177f, 0.3642f, // 16 | WEEK_TRANSPORT_ACTIVITY_COUNT: 0
    0.0f, -0.0486f, -0.0505f, -0.1095f // 17 | WEEK_SHOPPING_ACTIVITY_COUNT: 0
};


inline constexpr auto TransportTimeBudgetUtilitySimdWeights = fastchoice::pad_weights<4, 4>(TransportTimeBudgetUtilityPackedWeights);

template<bool Padded>
struct TransportTimeBudgetUtilityImpl {
    static constexpr std::size_t alternative_count = 4;
    static constexpr std::size_t padded_alternative_count = 4;
    static constexpr std::size_t row_count = 18;
    static constexpr std::size_t category_count = 2;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t DAY_TRANSPORT_ACTIVITY_COUNT_OFFSET = 8;
    static constexpr std::size_t DAY_TRANSPORT_ACTIVITY_COUNT_ROWS = 7;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_OFFSET = 15;
    static constexpr std::size_t WEEK_WORK_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_TRANSPORT_ACTIVITY_COUNT_OFFSET = 16;
    static constexpr std::size_t WEEK_TRANSPORT_ACTIVITY_COUNT_ROWS = 1;
    static constexpr std::size_t WEEK_SHOPPING_ACTIVITY_COUNT_OFFSET = 17;
    static constexpr std::size_t WEEK_SHOPPING_ACTIVITY_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? TransportTimeBudgetUtilitySimdWeights.data() : TransportTimeBudgetUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto day_transport_activity_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countActivitiesCategory(dayIndex, ActivityType::TRANSPORT));
        assert(day_transport_activity_countCategoryIndex < DAY_TRANSPORT_ACTIVITY_COUNT_ROWS);
        const auto day_transport_activity_countRow = DAY_TRANSPORT_ACTIVITY_COUNT_OFFSET + day_transport_activity_countCategoryIndex;

        const float week_work_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::WORK));

        const float week_transport_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::TRANSPORT));

        const float week_shopping_activity_countValue = static_cast<float>(mobilityWeek.tracker.countActivities(ActivityType::SHOPPING));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[day_transport_activity_countRow * stride + a]
                + week_work_activity_countValue * weights[WEEK_WORK_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_transport_activity_countValue * weights[WEEK_TRANSPORT_ACTIVITY_COUNT_OFFSET * stride + a]
                + week_shopping_activity_countValue * weights[WEEK_SHOPPING_ACTIVITY_COUNT_OFFSET * stride + a];
        }
    }
};

using TransportTimeBudgetUtility = TransportTimeBudgetUtilityImpl<fastchoice::simd_padding>;
