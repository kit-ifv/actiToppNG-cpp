#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"
#include "activity_plan_budgets.hpp"

#include <array>

inline constexpr std::array<float, 98> ActivityStandardDurationUtilityPackedWeights{
    0.3709f, 0.0f, // 0 | BASE: 0
    0.05f, 0.0f, // 1 | EMPLOYMENT: 0
    -0.1152f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0f, // 12 | DAY: 4
    0.3699f, 0.0f, // 13 | DAY: 5
    0.3027f, 0.0f, // 14 | DAY: 6
    -0.561f, 0.0f, // 15 | ACTIVITY_TYPE: 0
    0.0f, 0.0f, // 16 | ACTIVITY_TYPE: 1
    0.0f, 0.0f, // 17 | ACTIVITY_TYPE: 2
    0.0f, 0.0f, // 18 | ACTIVITY_TYPE: 3
    0.0f, 0.0f, // 19 | ACTIVITY_TYPE: 4
    -0.7771f, 0.0f, // 20 | ACTIVITY_TYPE: 5
    -0.7774f, 0.0f, // 21 | ACTS_IN_TOUR: 0
    -0.5889f, 0.0f, // 22 | ACTS_IN_TOUR: 1
    -0.3665f, 0.0f, // 23 | ACTS_IN_TOUR: 2
    0.0f, 0.0f, // 24 | ACTS_IN_TOUR: 3
    0.0f, 0.0f, // 25 | ACTS_IN_TOUR: 4
    -0.3783f, 0.0f, // 26 | NUM_ACTS_IN_DAY: 0
    -0.2701f, 0.0f, // 27 | NUM_ACTS_IN_DAY: 1
    -0.1396f, 0.0f, // 28 | NUM_ACTS_IN_DAY: 2
    0.0f, 0.0f, // 29 | NUM_ACTS_IN_DAY: 3
    0.0f, 0.0f, // 30 | NUM_ACTS_IN_DAY: 4
    0.0f, 0.0f, // 31 | NUM_ACTS_IN_DAY: 5
    0.0f, 0.0f, // 32 | NUM_ACTS_IN_DAY: 6
    0.303f, 0.0f, // 33 | NUM_TOURS_IN_DAY: 0
    0.0732f, 0.0f, // 34 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, // 35 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, // 36 | NUM_TOURS_IN_DAY: 3
    -1.5198f, 0.0f, // 37 | AVERAGE_TIME_PER_ACTIVITY: 0
    -1.3527f, 0.0f, // 38 | AVERAGE_TIME_PER_ACTIVITY: 1
    -0.4782f, 0.0f, // 39 | AVERAGE_TIME_PER_ACTIVITY: 2
    -0.3813f, 0.0f, // 40 | AVERAGE_TIME_PER_ACTIVITY: 3
    0.0175f, 0.0f, // 41 | AVERAGE_TIME_PER_ACTIVITY: 4
    0.6227f, 0.0f, // 42 | AVERAGE_TIME_PER_ACTIVITY: 5
    0.5606f, 0.0f, // 43 | AVERAGE_TIME_PER_ACTIVITY: 6
    0.6856f, 0.0f, // 44 | AVERAGE_TIME_PER_ACTIVITY: 7
    0.7753f, 0.0f, // 45 | AVERAGE_TIME_PER_ACTIVITY: 8
    0.7963f, 0.0f, // 46 | AVERAGE_TIME_PER_ACTIVITY: 9
    0.0f, 0.0f, // 47 | AVERAGE_TIME_PER_ACTIVITY: 10
    -0.8515f, 0.0f // 48 | ACTIVITY_COUNT_PER_PURPOSE_DAY: 0
};


inline constexpr auto ActivityStandardDurationUtilitySimdWeights = fastchoice::pad_weights<2, 2>(ActivityStandardDurationUtilityPackedWeights);

template<bool Padded>
struct ActivityStandardDurationUtilityImpl {
    static constexpr std::size_t alternative_count = 2;
    static constexpr std::size_t padded_alternative_count = 2;
    static constexpr std::size_t row_count = 49;
    static constexpr std::size_t category_count = 7;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t DAY_OFFSET = 8;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t ACTIVITY_TYPE_OFFSET = 15;
    static constexpr std::size_t ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t ACTS_IN_TOUR_OFFSET = 21;
    static constexpr std::size_t ACTS_IN_TOUR_ROWS = 5;
    static constexpr std::size_t NUM_ACTS_IN_DAY_OFFSET = 26;
    static constexpr std::size_t NUM_ACTS_IN_DAY_ROWS = 7;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 33;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_OFFSET = 37;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_ROWS = 11;
    static constexpr std::size_t ACTIVITY_COUNT_PER_PURPOSE_DAY_OFFSET = 48;
    static constexpr std::size_t ACTIVITY_COUNT_PER_PURPOSE_DAY_ROWS = 1;
    const float* __restrict weights =
        Padded ? ActivityStandardDurationUtilitySimdWeights.data() : ActivityStandardDurationUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex,
        mobility::Index activityIndex,
        const mobility::TimeBudgets &budgets
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.activities[activityIndex].type);
        assert(activity_typeCategoryIndex < ACTIVITY_TYPE_ROWS);
        const auto activity_typeRow = ACTIVITY_TYPE_OFFSET + activity_typeCategoryIndex;

        const auto acts_in_tourCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 4 ? n - 1 : 4u;
    })(mobilityWeek.tours[tourIndex].activities.size()));
        assert(acts_in_tourCategoryIndex < ACTS_IN_TOUR_ROWS);
        const auto acts_in_tourRow = ACTS_IN_TOUR_OFFSET + acts_in_tourCategoryIndex;

        const auto num_acts_in_dayCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 6 ? n - 1 : 6u;
    })(mobilityWeek.days[dayIndex].mobile_activity_count));
        assert(num_acts_in_dayCategoryIndex < NUM_ACTS_IN_DAY_ROWS);
        const auto num_acts_in_dayRow = NUM_ACTS_IN_DAY_OFFSET + num_acts_in_dayCategoryIndex;

        const auto num_tours_in_dayCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 3 ? n - 1 : 3u;
    })(mobilityWeek.days[dayIndex].tours.size()));
        assert(num_tours_in_dayCategoryIndex < NUM_TOURS_IN_DAY_ROWS);
        const auto num_tours_in_dayRow = NUM_TOURS_IN_DAY_OFFSET + num_tours_in_dayCategoryIndex;

        const auto average_time_per_activityCategoryIndex = static_cast<std::size_t>(budgets.averageTimeCategory(
    mobilityWeek.activities[activityIndex].type,
    dayIndex,
    mobilityWeek.tracker
));
        assert(average_time_per_activityCategoryIndex < AVERAGE_TIME_PER_ACTIVITY_ROWS);
        const auto average_time_per_activityRow = AVERAGE_TIME_PER_ACTIVITY_OFFSET + average_time_per_activityCategoryIndex;

        const float activity_count_per_purpose_dayValue = static_cast<float>(static_cast<float>(
        mobilityWeek.tracker.countActivities(
            mobilityWeek.activities[activityIndex].type
        ) == mobilityWeek.tracker.countDays(
            mobilityWeek.activities[activityIndex].type
        )
    ));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[activity_typeRow * stride + a]
                + weights[acts_in_tourRow * stride + a]
                + weights[num_acts_in_dayRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[average_time_per_activityRow * stride + a]
                + activity_count_per_purpose_dayValue * weights[ACTIVITY_COUNT_PER_PURPOSE_DAY_OFFSET * stride + a];
        }
    }
};

using ActivityStandardDurationUtility = ActivityStandardDurationUtilityImpl<fastchoice::simd_padding>;
