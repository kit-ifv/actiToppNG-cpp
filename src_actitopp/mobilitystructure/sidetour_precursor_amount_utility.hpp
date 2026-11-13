#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 192> SideTourPrecursorUtilityPackedWeights{
    0.0f, -1.5334f, -2.6983f, -3.3992f, -4.5555f, -4.4273f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | AGE: 0
    0.0f, 0.3741f, 0.3858f, 0.3273f, 0.1626f, 0.4454f, // 2 | AGE: 1
    0.0f, 0.3741f, 0.3858f, 0.3273f, 0.1626f, 0.4454f, // 3 | AGE: 2
    0.0f, 0.229f, 0.1643f, 0.0822f, 0.0455f, 0.08f, // 4 | AGE: 3
    0.0f, 0.0832f, 0.1188f, 0.0762f, 0.0991f, 0.4022f, // 5 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | DAY: 4
    0.0f, -0.172f, -0.2537f, -0.3903f, -0.2954f, -0.5969f, // 13 | DAY: 5
    0.0f, -0.5308f, -1.0807f, -1.3523f, -1.0478f, -2.2775f, // 14 | DAY: 6
    0.0f, -0.3789f, -0.1161f, -0.7125f, -0.283f, -0.9325f, // 15 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.1317f, 0.0488f, -0.1926f, 0.0747f, -0.7311f, // 17 | TOUR_ACTIVITY_TYPE: 2
    0.0f, -0.4666f, -0.258f, -0.5158f, -0.1849f, -0.41f, // 18 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | TOUR_ACTIVITY_TYPE: 4
    0.0f, -1.4326f, -1.1785f, -1.9518f, -1.5008f, -2.6543f, // 20 | TOUR_ACTIVITY_TYPE: 5
    0.0f, -0.5963f, -0.9454f, -0.9943f, -1.6154f, -1.8531f, // 21 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | TOUR_POSITION: 1
    0.0f, -0.7165f, -1.0733f, -1.5503f, -1.812f, -1.8879f, // 23 | TOUR_POSITION: 2
    0.0f, 1.0682f, 1.763f, 2.2201f, 2.4098f, 3.1419f, // 24 | NUM_TOURS_IN_DAY: 0
    0.0f, 0.5393f, 0.8818f, 1.028f, 1.2911f, 1.5784f, // 25 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 | NUM_TOURS_IN_DAY: 3
    0.0f, -3.1187f, -4.9836f, -16.8269f, -17.0225f, -17.3409f, // 28 | AVG_NUM_ACT: 0
    0.0f, -1.4959f, -2.3602f, -3.5207f, -4.046f, -5.4947f, // 29 | AVG_NUM_ACT: 1
    0.0f, -0.5852f, -0.911f, -1.3387f, -1.6038f, -2.6838f, // 30 | AVG_NUM_ACT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 31 | AVG_NUM_ACT: 3
};


inline constexpr auto SideTourPrecursorUtilitySimdWeights = fastchoice::pad_weights<8, 6>(SideTourPrecursorUtilityPackedWeights);

template<bool Padded>
struct SideTourPrecursorUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 32;
    static constexpr std::size_t category_count = 6;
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
    static constexpr std::size_t AVG_NUM_ACT_OFFSET = 28;
    static constexpr std::size_t AVG_NUM_ACT_ROWS = 4;
    const float* __restrict weights =
        Padded ? SideTourPrecursorUtilitySimdWeights.data() : SideTourPrecursorUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine,
        const mobility::MobilityDraft &mobilityWeek,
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
                + weights[avg_num_actRow * stride + a];
        }
    }
};

using SideTourPrecursorUtility = SideTourPrecursorUtilityImpl<fastchoice::simd_padding>;
