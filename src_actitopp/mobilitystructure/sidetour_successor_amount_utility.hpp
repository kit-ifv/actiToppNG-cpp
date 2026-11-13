#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 216> SideTourSuccessorAmountUtilityPackedWeights{
    0.0f, -2.0784f, -3.1018f, -4.2932f, -5.1109f, -6.0107f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | AGE: 0
    0.0f, 0.2687f, 0.2799f, 0.3258f, 0.0873f, 0.0975f, // 2 | AGE: 1
    0.0f, 0.2687f, 0.2799f, 0.3258f, 0.0873f, 0.0975f, // 3 | AGE: 2
    0.0f, 0.1531f, 0.177f, 0.2295f, -0.0376f, 0.0277f, // 4 | AGE: 3
    0.0f, 0.1606f, 0.2119f, 0.31f, -0.1265f, 0.045f, // 5 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | DAY: 4
    0.0f, -0.3161f, -0.4062f, -0.6776f, -0.5851f, -0.5867f, // 13 | DAY: 5
    0.0f, -0.6726f, -0.9829f, -1.1956f, -1.4169f, -1.6875f, // 14 | DAY: 6
    0.0f, 0.5193f, 0.8456f, 0.9072f, 1.1357f, 1.0696f, // 15 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | TOUR_ACTIVITY_TYPE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | TOUR_ACTIVITY_TYPE: 4
    0.0f, 0.0403f, 0.564f, 0.4734f, 0.9179f, 0.7483f, // 20 | TOUR_ACTIVITY_TYPE: 5
    0.0f, -0.5151f, -0.8201f, -1.0606f, -1.1327f, -1.0865f, // 21 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | TOUR_POSITION: 1
    0.0f, -0.723f, -1.4016f, -1.4953f, -1.5191f, -1.388f, // 23 | TOUR_POSITION: 2
    0.0f, 1.2483f, 1.8677f, 2.4447f, 2.9222f, 3.6449f, // 24 | NUM_TOURS_IN_DAY: 0
    0.0f, 0.5485f, 0.8603f, 1.049f, 1.4016f, 1.7386f, // 25 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 | NUM_TOURS_IN_DAY: 3
    0.0f, 0.8519f, 0.4102f, 0.5124f, 0.3907f, 0.3098f, // 28 | NUM_ACT_BEFORE_MAIN_ACT: 0
    0.0f, 0.4943f, 0.191f, 0.1081f, -0.0821f, 0.2972f, // 29 | NUM_ACT_BEFORE_MAIN_ACT: 1
    0.0f, 0.3991f, 0.1471f, 0.0437f, 0.0576f, 0.3875f, // 30 | NUM_ACT_BEFORE_MAIN_ACT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 31 | NUM_ACT_BEFORE_MAIN_ACT: 3
    0.0f, -2.6058f, -5.0522f, -16.282f, -16.6839f, -16.8479f, // 32 | AVG_NUM_ACT: 0
    0.0f, -1.1583f, -2.3127f, -3.3737f, -4.5298f, -6.0334f, // 33 | AVG_NUM_ACT: 1
    0.0f, -0.463f, -0.8452f, -1.2953f, -1.8738f, -2.6684f, // 34 | AVG_NUM_ACT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 35 | AVG_NUM_ACT: 3
};


inline constexpr auto SideTourSuccessorAmountUtilitySimdWeights = fastchoice::pad_weights<8, 6>(SideTourSuccessorAmountUtilityPackedWeights);

template<bool Padded>
struct SideTourSuccessorAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 36;
    static constexpr std::size_t category_count = 7;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t AGE_OFFSET = 1;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t DAY_OFFSET = 8;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_OFFSET = 15;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t TOUR_POSITION_OFFSET = 21;
    static constexpr std::size_t TOUR_POSITION_ROWS = 3;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 24;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t NUM_ACT_BEFORE_MAIN_ACT_OFFSET = 28;
    static constexpr std::size_t NUM_ACT_BEFORE_MAIN_ACT_ROWS = 4;
    static constexpr std::size_t AVG_NUM_ACT_OFFSET = 32;
    static constexpr std::size_t AVG_NUM_ACT_ROWS = 4;
    const float* __restrict weights =
        Padded ? SideTourSuccessorAmountUtilitySimdWeights.data() : SideTourSuccessorAmountUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex
    ) const {
        const auto ageCategoryIndex = static_cast<std::size_t>(person.age_category);
        assert(ageCategoryIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[tourIndex].purpose);
        assert(tour_activity_typeCategoryIndex < TOUR_ACTIVITY_TYPE_ROWS);
        const auto tour_activity_typeRow = TOUR_ACTIVITY_TYPE_OFFSET + tour_activity_typeCategoryIndex;

        const auto tour_positionCategoryIndex = static_cast<std::size_t>((tourIndex < mobilityWeek.days[dayIndex].main_tour ? 0u :
        tourIndex > mobilityWeek.days[dayIndex].main_tour ? 2u : 1u));
        assert(tour_positionCategoryIndex < TOUR_POSITION_ROWS);
        const auto tour_positionRow = TOUR_POSITION_OFFSET + tour_positionCategoryIndex;

        const auto num_tours_in_dayCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 3 ? n - 1 : 3u;
    })(mobilityWeek.days[dayIndex].tours.size()));
        assert(num_tours_in_dayCategoryIndex < NUM_TOURS_IN_DAY_ROWS);
        const auto num_tours_in_dayRow = NUM_TOURS_IN_DAY_OFFSET + num_tours_in_dayCategoryIndex;

        const auto num_act_before_main_actCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 3 ? n - 1 : 3u;
    })(mobilityWeek.tours[tourIndex].main_activity
       - mobilityWeek.tours[tourIndex].activities.begin));
        assert(num_act_before_main_actCategoryIndex < NUM_ACT_BEFORE_MAIN_ACT_ROWS);
        const auto num_act_before_main_actRow = NUM_ACT_BEFORE_MAIN_ACT_OFFSET + num_act_before_main_actCategoryIndex;

        const auto avg_num_actCategoryIndex = static_cast<std::size_t>((weekRoutine.averageAmountOfActivities >= 1 &&
        weekRoutine.averageAmountOfActivities <= 3
        ? static_cast<unsigned>(weekRoutine.averageAmountOfActivities - 1)
        : 3u));
        assert(avg_num_actCategoryIndex < AVG_NUM_ACT_ROWS);
        const auto avg_num_actRow = AVG_NUM_ACT_OFFSET + avg_num_actCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[ageRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[tour_activity_typeRow * stride + a]
                + weights[tour_positionRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[num_act_before_main_actRow * stride + a]
                + weights[avg_num_actRow * stride + a];
        }
    }
};

using SideTourSuccessorAmountUtility = SideTourSuccessorAmountUtilityImpl<fastchoice::simd_padding>;
