#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"
#include "start_time_categories.hpp"

#include <array>

inline constexpr std::array<float, 78> UsePreferedTourStartUtilityPackedWeights{
    -0.2409f, 0.0f, // 0 | BASE: 0
    -0.8706f, 0.0f, // 1 | AGE: 0
    0.0f, 0.0f, // 2 | AGE: 1
    0.0f, 0.0f, // 3 | AGE: 2
    0.0f, 0.0f, // 4 | AGE: 3
    0.0f, 0.0f, // 5 | AGE: 4
    0.0f, 0.0f, // 6 | AGE: 5
    0.0f, 0.0f, // 7 | AGE: 6
    0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0f, // 12 | DAY: 4
    1.4061f, 0.0f, // 13 | DAY: 5
    1.7576f, 0.0f, // 14 | DAY: 6
    -0.3522f, 0.0f, // 15 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, // 16 | TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.0f, // 17 | TOUR_ACTIVITY_TYPE: 2
    0.0f, 0.0f, // 18 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, // 19 | TOUR_ACTIVITY_TYPE: 4
    0.0f, 0.0f, // 20 | TOUR_ACTIVITY_TYPE: 5
    -0.1876f, 0.0f, // 21 | ACTS_IN_TOUR: 0
    0.0f, 0.0f, // 22 | ACTS_IN_TOUR: 1
    0.0f, 0.0f, // 23 | ACTS_IN_TOUR: 2
    0.0f, 0.0f, // 24 | ACTS_IN_TOUR: 3
    0.0f, 0.0f, // 25 | ACTS_IN_TOUR: 4
    -0.1871f, 0.0f, // 26 | SPECIFIC_TOUR_STARTTIME: 0
    -0.3214f, 0.0f, // 27 | SPECIFIC_TOUR_STARTTIME: 1
    0.0f, 0.0f, // 28 | SPECIFIC_TOUR_STARTTIME: 2
    0.0f, 0.0f, // 29 | DURATION_TOUR: 0
    0.319f, 0.0f, // 30 | DURATION_TOUR: 1
    -0.5283f, 0.0f, // 31 | DURATION_TOUR: 2
    -0.512f, 0.0f, // 32 | DURATION_TOUR: 3
    -0.9989f, 0.0f, // 33 | DURATION_TOUR: 4
    -1.0021f, 0.0f, // 34 | DURATION_TOUR: 5
    0.0f, 0.0f, // 35 | DURATION_BEFORE_MAIN_TOUR: 0
    0.8132f, 0.0f, // 36 | DURATION_BEFORE_MAIN_TOUR: 1
    -0.3678f, 0.0f, // 37 | PRE_MAIN_TOUR_COUNT: 0
    -0.2897f, 0.0f // 38 | POST_MAIN_TOUR_COUNT: 0
};


inline constexpr auto UsePreferedTourStartUtilitySimdWeights = fastchoice::pad_weights<2, 2>(UsePreferedTourStartUtilityPackedWeights);

template<bool Padded>
struct UsePreferedTourStartUtilityImpl {
    static constexpr std::size_t alternative_count = 2;
    static constexpr std::size_t padded_alternative_count = 2;
    static constexpr std::size_t row_count = 39;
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
    static constexpr std::size_t ACTS_IN_TOUR_OFFSET = 21;
    static constexpr std::size_t ACTS_IN_TOUR_ROWS = 5;
    static constexpr std::size_t SPECIFIC_TOUR_STARTTIME_OFFSET = 26;
    static constexpr std::size_t SPECIFIC_TOUR_STARTTIME_ROWS = 3;
    static constexpr std::size_t DURATION_TOUR_OFFSET = 29;
    static constexpr std::size_t DURATION_TOUR_ROWS = 6;
    static constexpr std::size_t DURATION_BEFORE_MAIN_TOUR_OFFSET = 35;
    static constexpr std::size_t DURATION_BEFORE_MAIN_TOUR_ROWS = 2;
    static constexpr std::size_t PRE_MAIN_TOUR_COUNT_OFFSET = 37;
    static constexpr std::size_t PRE_MAIN_TOUR_COUNT_ROWS = 1;
    static constexpr std::size_t POST_MAIN_TOUR_COUNT_OFFSET = 38;
    static constexpr std::size_t POST_MAIN_TOUR_COUNT_ROWS = 1;
    const float* __restrict weights =
        Padded ? UsePreferedTourStartUtilitySimdWeights.data() : UsePreferedTourStartUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex,
        int preferredHistogramStart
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

        const auto acts_in_tourCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 4 ? n - 1 : 4u;
    })(mobilityWeek.tours[tourIndex].activities.size()));
        assert(acts_in_tourCategoryIndex < ACTS_IN_TOUR_ROWS);
        const auto acts_in_tourRow = ACTS_IN_TOUR_OFFSET + acts_in_tourCategoryIndex;

        const auto specific_tour_starttimeCategoryIndex = static_cast<std::size_t>(preferredStartCategory(preferredHistogramStart));
        assert(specific_tour_starttimeCategoryIndex < SPECIFIC_TOUR_STARTTIME_ROWS);
        const auto specific_tour_starttimeRow = SPECIFIC_TOUR_STARTTIME_OFFSET + specific_tour_starttimeCategoryIndex;

        const auto duration_tourCategoryIndex = static_cast<std::size_t>(mobilityWeek.durationOfTourCategory(tourIndex));
        assert(duration_tourCategoryIndex < DURATION_TOUR_ROWS);
        const auto duration_tourRow = DURATION_TOUR_OFFSET + duration_tourCategoryIndex;

        const auto duration_before_main_tourCategoryIndex = mobilityWeek.durationBeforeMainTourIn1To120(dayIndex);
        assert(duration_before_main_tourCategoryIndex < DURATION_BEFORE_MAIN_TOUR_ROWS);
        const auto duration_before_main_tourRow = DURATION_BEFORE_MAIN_TOUR_OFFSET + duration_before_main_tourCategoryIndex;

        const float pre_main_tour_countValue = static_cast<float>((mobilityWeek.days[dayIndex].mobile()
        ? mobilityWeek.days[dayIndex].main_tour -
          mobilityWeek.days[dayIndex].tours.begin : 0u));

        const float post_main_tour_countValue = static_cast<float>((mobilityWeek.days[dayIndex].mobile()
        ? mobilityWeek.days[dayIndex].tours.end -
          mobilityWeek.days[dayIndex].main_tour - 1u : 0u));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[ageRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[tour_activity_typeRow * stride + a]
                + weights[acts_in_tourRow * stride + a]
                + weights[specific_tour_starttimeRow * stride + a]
                + weights[duration_tourRow * stride + a]
                + weights[duration_before_main_tourRow * stride + a]
                + pre_main_tour_countValue * weights[PRE_MAIN_TOUR_COUNT_OFFSET * stride + a]
                + post_main_tour_countValue * weights[POST_MAIN_TOUR_COUNT_OFFSET * stride + a];
        }
    }
};

using UsePreferedTourStartUtility = UsePreferedTourStartUtilityImpl<fastchoice::simd_padding>;
