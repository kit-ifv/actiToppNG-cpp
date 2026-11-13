#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 230> SideActivityTypeUtilityPackedWeights{
    -1.6982f, 0.0f, -0.2896f, -0.5102f, -1.2102f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | DAY: 3
    -0.2467f, 0.0f, -0.00215f, -0.0264f, -0.5384f, // 5 | DAY: 4
    -1.4383f, 0.0f, -0.374f, -0.6922f, -3.0813f, // 6 | DAY: 5
    -1.7615f, 0.0f, -2.0753f, -0.9313f, -2.7102f, // 7 | DAY: 6
    2.916f, 0.0f, 0.9678f, 1.0137f, 1.1085f, // 8 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | TOUR_ACTIVITY_TYPE: 1
    1.0241f, 0.0f, 1.7814f, 1.1928f, 0.8789f, // 10 | TOUR_ACTIVITY_TYPE: 2
    0.8938f, 0.0f, 1.1717f, 1.3146f, -0.1551f, // 11 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | TOUR_ACTIVITY_TYPE: 4
    1.4195f, 0.0f, 0.6501f, 0.5672f, 1.312f, // 13 | TOUR_ACTIVITY_TYPE: 5
    -0.5643f, 0.0f, -0.0343f, 0.0241f, -0.1757f, // 14 | MAIN_TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | MAIN_TOUR_ACTIVITY_TYPE: 1
    0.2582f, 0.0f, -0.1403f, -0.0995f, -0.2551f, // 16 | MAIN_TOUR_ACTIVITY_TYPE: 2
    0.2261f, 0.0f, -0.2957f, -0.0195f, -0.3626f, // 17 | MAIN_TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | MAIN_TOUR_ACTIVITY_TYPE: 4
    -0.2211f, 0.0f, -0.1284f, -0.2241f, -0.8118f, // 19 | MAIN_TOUR_ACTIVITY_TYPE: 5
    0.2652f, 0.0f, 0.4685f, 0.3259f, -0.1735f, // 20 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | TOUR_POSITION: 1
    -0.0328f, 0.0f, -0.1368f, 0.3171f, -1.2508f, // 22 | TOUR_POSITION: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | ACTIVITY_BEFORE_MAIN: 0
    0.8281f, 0.0f, -0.1613f, 0.5881f, 0.9232f, // 24 | ACTIVITY_BEFORE_MAIN: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 25 | ACTS_IN_TOUR: 0
    -1.1914f, 0.0f, 0.4346f, 0.3532f, -0.0548f, // 26 | ACTS_IN_TOUR: 1
    -0.3814f, 0.0f, 0.1806f, 0.4179f, 0.4142f, // 27 | ACTS_IN_TOUR: 2
    -0.426f, 0.0f, 0.1775f, 0.1415f, 0.0536f, // 28 | ACTS_IN_TOUR: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 29 | ACTS_IN_TOUR: 4
    -16.2867f, 0.0f, -0.0357f, -0.0887f, -0.1357f, // 30 | WORK_DAY_COUNT: 0
    -0.7809f, 0.0f, -0.0262f, -0.1132f, -0.1555f, // 31 | WORK_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 32 | WORK_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 | WORK_DAY_COUNT: 3
    0.205f, 0.0f, 0.1476f, 0.0895f, -20.7038f, // 34 | EDUCATION_DAY_COUNT: 0
    0.505f, 0.0f, 0.1196f, -0.1142f, -1.3224f, // 35 | EDUCATION_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 36 | EDUCATION_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 37 | EDUCATION_DAY_COUNT: 3
    0.5511f, 0.0f, -16.8443f, 0.2009f, -0.1372f, // 38 | SHOPPING_DAY_COUNT: 0
    0.4023f, 0.0f, -1.2287f, 0.1095f, -0.0549f, // 39 | SHOPPING_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 40 | SHOPPING_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 41 | SHOPPING_DAY_COUNT: 3
    0.2282f, 0.0f, -0.1487f, -17.9573f, 0.2432f, // 42 | TRANSPORT_DAY_COUNT: 0
    0.1984f, 0.0f, -0.0937f, -1.3423f, 0.3539f, // 43 | TRANSPORT_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 44 | TRANSPORT_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 45 | TRANSPORT_DAY_COUNT: 3
};


inline constexpr auto SideActivityTypeUtilitySimdWeights = fastchoice::pad_weights<8, 5>(SideActivityTypeUtilityPackedWeights);

template<bool Padded>
struct SideActivityTypeUtilityImpl {
    static constexpr std::size_t alternative_count = 5;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 46;
    static constexpr std::size_t category_count = 10;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t DAY_OFFSET = 1;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_OFFSET = 8;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_OFFSET = 14;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t TOUR_POSITION_OFFSET = 20;
    static constexpr std::size_t TOUR_POSITION_ROWS = 3;
    static constexpr std::size_t ACTIVITY_BEFORE_MAIN_OFFSET = 23;
    static constexpr std::size_t ACTIVITY_BEFORE_MAIN_ROWS = 2;
    static constexpr std::size_t ACTS_IN_TOUR_OFFSET = 25;
    static constexpr std::size_t ACTS_IN_TOUR_ROWS = 5;
    static constexpr std::size_t WORK_DAY_COUNT_OFFSET = 30;
    static constexpr std::size_t WORK_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t EDUCATION_DAY_COUNT_OFFSET = 34;
    static constexpr std::size_t EDUCATION_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t SHOPPING_DAY_COUNT_OFFSET = 38;
    static constexpr std::size_t SHOPPING_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t TRANSPORT_DAY_COUNT_OFFSET = 42;
    static constexpr std::size_t TRANSPORT_DAY_COUNT_ROWS = 4;
    const float* __restrict weights =
        Padded ? SideActivityTypeUtilitySimdWeights.data() : SideActivityTypeUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex,
        mobility::Index activityIndex
    ) const {
        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[tourIndex].purpose);
        assert(tour_activity_typeCategoryIndex < TOUR_ACTIVITY_TYPE_ROWS);
        const auto tour_activity_typeRow = TOUR_ACTIVITY_TYPE_OFFSET + tour_activity_typeCategoryIndex;

        const auto main_tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[mobilityWeek.days[dayIndex].main_tour].purpose);
        assert(main_tour_activity_typeCategoryIndex < MAIN_TOUR_ACTIVITY_TYPE_ROWS);
        const auto main_tour_activity_typeRow = MAIN_TOUR_ACTIVITY_TYPE_OFFSET + main_tour_activity_typeCategoryIndex;

        const auto tour_positionCategoryIndex = static_cast<std::size_t>((tourIndex < mobilityWeek.days[dayIndex].main_tour ? 0u :
        tourIndex > mobilityWeek.days[dayIndex].main_tour ? 2u : 1u));
        assert(tour_positionCategoryIndex < TOUR_POSITION_ROWS);
        const auto tour_positionRow = TOUR_POSITION_OFFSET + tour_positionCategoryIndex;

        const auto activity_before_mainCategoryIndex = activityIndex < mobilityWeek.tours[tourIndex].main_activity;
        assert(activity_before_mainCategoryIndex < ACTIVITY_BEFORE_MAIN_ROWS);
        const auto activity_before_mainRow = ACTIVITY_BEFORE_MAIN_OFFSET + activity_before_mainCategoryIndex;

        const auto acts_in_tourCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 4 ? n - 1 : 4u;
    })(mobilityWeek.tours[tourIndex].activities.size()));
        assert(acts_in_tourCategoryIndex < ACTS_IN_TOUR_ROWS);
        const auto acts_in_tourRow = ACTS_IN_TOUR_OFFSET + acts_in_tourCategoryIndex;

        const auto work_day_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countDaysCategory(ActivityType::WORK));
        assert(work_day_countCategoryIndex < WORK_DAY_COUNT_ROWS);
        const auto work_day_countRow = WORK_DAY_COUNT_OFFSET + work_day_countCategoryIndex;

        const auto education_day_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countDaysCategory(ActivityType::EDUCATION));
        assert(education_day_countCategoryIndex < EDUCATION_DAY_COUNT_ROWS);
        const auto education_day_countRow = EDUCATION_DAY_COUNT_OFFSET + education_day_countCategoryIndex;

        const auto shopping_day_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countDaysCategory(ActivityType::SHOPPING));
        assert(shopping_day_countCategoryIndex < SHOPPING_DAY_COUNT_ROWS);
        const auto shopping_day_countRow = SHOPPING_DAY_COUNT_OFFSET + shopping_day_countCategoryIndex;

        const auto transport_day_countCategoryIndex = static_cast<std::size_t>(mobilityWeek.tracker.countDaysCategory(ActivityType::TRANSPORT));
        assert(transport_day_countCategoryIndex < TRANSPORT_DAY_COUNT_ROWS);
        const auto transport_day_countRow = TRANSPORT_DAY_COUNT_OFFSET + transport_day_countCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[dayRow * stride + a]
                + weights[tour_activity_typeRow * stride + a]
                + weights[main_tour_activity_typeRow * stride + a]
                + weights[tour_positionRow * stride + a]
                + weights[activity_before_mainRow * stride + a]
                + weights[acts_in_tourRow * stride + a]
                + weights[work_day_countRow * stride + a]
                + weights[education_day_countRow * stride + a]
                + weights[shopping_day_countRow * stride + a]
                + weights[transport_day_countRow * stride + a];
        }
    }
};

using SideActivityTypeUtility = SideActivityTypeUtilityImpl<fastchoice::simd_padding>;
