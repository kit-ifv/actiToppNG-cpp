#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 752> FirstTourStarttimeHistogramUtilityPackedWeights{
    0.0f, -0.1337f, 1.1075f, 2.5469f, 3.8551f, 4.6217f, 4.4222f, 3.9128f, 3.3745f, 2.5423f, 1.058f, 0.2472f, -1.1733f, -2.0173f, -11.3856f, -12.3619f, // 0 | BASE: 0
    0.0f, -0.5086f, 0.337f, 0.1945f, -0.1356f, -0.532f, -0.7762f, -0.6891f, -0.4841f, -0.4873f, -0.4555f, -0.1517f, 0.0013f, 0.1364f, 0.883f, 0.204f, // 1 | EMPLOYMENT: 0
    0.0f, 0.3488f, 0.2542f, 0.2841f, 0.5127f, 0.3566f, 0.1406f, 0.1775f, 0.3306f, 0.3461f, 0.4846f, 0.7182f, 0.6637f, 0.8564f, 1.2153f, 0.2523f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, -0.9165f, -0.2363f, -0.2845f, -0.8763f, -1.2926f, -1.4138f, -1.2435f, -0.6785f, -0.372f, -0.3618f, 0.2314f, 0.0348f, 0.6759f, 1.1697f, -0.1246f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, -0.4746f, -1.858f, -0.9391f, -0.7108f, -1.4738f, -1.24f, -0.991f, -0.5827f, -0.4176f, -0.2024f, 0.0672f, 0.1793f, 0.414f, 1.3234f, 0.9094f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | DAY: 4
    0.0f, -0.4974f, -0.9762f, -1.9285f, -1.7439f, -1.2557f, -0.9428f, -0.8001f, -0.69f, -0.8794f, -1.1237f, -1.2944f, -1.28f, -1.0871f, -0.585f, -0.2761f, // 13 | DAY: 5
    0.0f, -0.8705f, -1.6198f, -2.4587f, -2.4887f, -1.624f, -1.0307f, -0.8625f, -0.6943f, -0.7709f, -0.9296f, -1.432f, -1.6058f, -2.1213f, -1.6312f, -1.7526f, // 14 | DAY: 6
    0.0f, 1.6367f, 0.5191f, 0.2022f, 0.4169f, -0.2514f, -1.0895f, -1.5961f, -1.3508f, -1.9024f, -2.9762f, -2.5225f, -2.8277f, -2.789f, -0.1342f, -0.9661f, // 15 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.7627f, 0.6589f, 2.0289f, 2.6062f, 2.6471f, 2.7512f, 2.8701f, 2.6825f, 1.9531f, 1.894f, 1.9566f, 1.7132f, 0.7901f, 0.0826f, -0.9766f, // 17 | TOUR_ACTIVITY_TYPE: 2
    0.0f, -0.6238f, -1.0968f, -0.9277f, -0.3571f, -1.095f, -2.0437f, -2.2687f, -1.5373f, -1.8545f, -1.6234f, -1.8063f, -1.6445f, -1.7908f, -0.8394f, -0.00958f, // 18 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | TOUR_ACTIVITY_TYPE: 4
    0.0f, 8.2613f, 7.1522f, 8.4351f, 8.9852f, 7.3939f, 6.7033f, 6.3985f, 5.5946f, 4.9731f, 4.5461f, 4.9536f, 5.9255f, 6.1523f, 1.4912f, -5.4409f, // 20 | TOUR_ACTIVITY_TYPE: 5
    0.0f, -0.6176f, 0.2378f, -0.2131f, -0.7481f, -0.9756f, -1.0114f, -0.9782f, -0.9828f, -0.6358f, -0.0325f, -0.3239f, -0.2651f, -0.5657f, -2.0321f, -0.9815f, // 21 | MAIN_TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | MAIN_TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | MAIN_TOUR_ACTIVITY_TYPE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 24 | MAIN_TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 25 | MAIN_TOUR_ACTIVITY_TYPE: 4
    0.0f, 7.7944f, 10.4759f, 9.7669f, 9.1624f, 8.9596f, 8.5223f, 8.0052f, 8.4825f, 8.2707f, 8.3581f, 7.8933f, 6.4602f, 6.7978f, 1.0188f, 8.1348f, // 26 | MAIN_TOUR_ACTIVITY_TYPE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 | IS_MAIN_TOUR: 0
    0.0f, 0.7023f, 1.0535f, 1.1535f, 1.0441f, 0.8729f, 0.8928f, 0.8028f, 0.6869f, 0.619f, 0.6986f, 0.2995f, 0.0487f, -0.7814f, 0.4079f, 1.0548f, // 28 | IS_MAIN_TOUR: 1
    0.0f, 0.4699f, 1.0225f, 0.1961f, -0.0832f, -0.2261f, 0.0974f, 0.2553f, 0.4333f, 0.9673f, 1.1439f, 1.4283f, 1.6995f, 2.5463f, 2.433f, 2.2672f, // 29 | NUM_ACTS_IN_DAY: 0
    0.0f, 0.2401f, 0.5641f, -0.00715f, -0.1055f, -0.1947f, -0.0308f, 0.0736f, 0.1689f, 0.4931f, 0.519f, 0.7469f, 0.7944f, 1.2179f, 0.526f, 0.8592f, // 30 | NUM_ACTS_IN_DAY: 1
    0.0f, 0.00617f, 0.304f, 0.0532f, -0.0237f, -0.00978f, 0.1814f, 0.2287f, 0.2511f, 0.4294f, 0.506f, 0.5932f, 0.6316f, 0.7188f, 0.7394f, 0.6487f, // 31 | NUM_ACTS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 32 | NUM_ACTS_IN_DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 | NUM_ACTS_IN_DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 34 | NUM_ACTS_IN_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 35 | NUM_ACTS_IN_DAY: 6
    0.0f, -0.4016f, -0.8536f, -0.1057f, -0.0644f, 0.4128f, 0.7382f, 1.1122f, 1.6364f, 2.6208f, 3.0914f, 3.7792f, 4.9392f, 6.1616f, 11.8067f, 10.8519f, // 36 | NUM_TOURS_IN_DAY: 0
    0.0f, -0.1077f, -0.4556f, -0.1588f, -0.1046f, 0.2266f, 0.5701f, 0.76f, 0.9721f, 1.4083f, 1.7569f, 2.0921f, 2.584f, 2.8645f, 9.1358f, 0.3718f, // 37 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 38 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 39 | NUM_TOURS_IN_DAY: 3
    0.0f, -0.2188f, 0.2218f, 0.7858f, 1.027f, 0.6486f, 0.6301f, 0.5215f, 0.59f, 0.1695f, -0.2582f, -0.3337f, -0.022f, -0.3291f, -0.00895f, 0.2461f, // 40 | DURATION_ACT_DAY: 0
    0.0f, 0.0332f, 1.0789f, 1.5311f, 1.4431f, 0.9674f, 0.7631f, 0.5331f, 0.4405f, -0.3192f, -0.7296f, -1.2064f, -1.3563f, -1.4299f, -0.8398f, 0.0153f, // 41 | DURATION_ACT_DAY: 1
    0.0f, 0.2295f, 1.8665f, 1.8958f, 1.6668f, 1.0652f, 0.5666f, 0.0938f, 0.1122f, -0.6882f, -1.3569f, -1.5084f, -2.5462f, -2.1335f, 0.8992f, -0.0564f, // 42 | DURATION_ACT_DAY: 2
    0.0f, 0.0628f, 1.2577f, 1.2736f, 0.8321f, 0.0481f, -0.5794f, -0.9776f, -1.4073f, -2.1059f, -2.2945f, -2.6798f, -2.4981f, -1.7101f, -1.5157f, -0.8193f, // 43 | DURATION_ACT_DAY: 3
    0.0f, 0.3127f, 1.6419f, 1.4358f, 0.9095f, 0.2603f, -0.4997f, -1.1326f, -1.2739f, -1.9049f, -1.812f, -1.2844f, -0.9806f, -1.3507f, -1.6072f, -0.5186f, // 44 | DURATION_ACT_DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 45 | DURATION_ACT_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 46 | DURATION_ACT_DAY: 6
};


inline constexpr auto FirstTourStarttimeHistogramUtilitySimdWeights = fastchoice::pad_weights<16, 16>(FirstTourStarttimeHistogramUtilityPackedWeights);

template<bool Padded>
struct FirstTourStarttimeHistogramUtilityImpl {
    static constexpr std::size_t alternative_count = 16;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 47;
    static constexpr std::size_t category_count = 8;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t DAY_OFFSET = 8;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_OFFSET = 15;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_OFFSET = 21;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t IS_MAIN_TOUR_OFFSET = 27;
    static constexpr std::size_t IS_MAIN_TOUR_ROWS = 2;
    static constexpr std::size_t NUM_ACTS_IN_DAY_OFFSET = 29;
    static constexpr std::size_t NUM_ACTS_IN_DAY_ROWS = 7;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 36;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t DURATION_ACT_DAY_OFFSET = 40;
    static constexpr std::size_t DURATION_ACT_DAY_ROWS = 7;
    const float* __restrict weights =
        Padded ? FirstTourStarttimeHistogramUtilitySimdWeights.data() : FirstTourStarttimeHistogramUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[tourIndex].purpose);
        assert(tour_activity_typeCategoryIndex < TOUR_ACTIVITY_TYPE_ROWS);
        const auto tour_activity_typeRow = TOUR_ACTIVITY_TYPE_OFFSET + tour_activity_typeCategoryIndex;

        const auto main_tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[mobilityWeek.days[dayIndex].main_tour].purpose);
        assert(main_tour_activity_typeCategoryIndex < MAIN_TOUR_ACTIVITY_TYPE_ROWS);
        const auto main_tour_activity_typeRow = MAIN_TOUR_ACTIVITY_TYPE_OFFSET + main_tour_activity_typeCategoryIndex;

        const auto is_main_tourCategoryIndex = tourIndex == mobilityWeek.days[dayIndex].main_tour;
        assert(is_main_tourCategoryIndex < IS_MAIN_TOUR_ROWS);
        const auto is_main_tourRow = IS_MAIN_TOUR_OFFSET + is_main_tourCategoryIndex;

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

        const auto duration_act_dayCategoryIndex = static_cast<std::size_t>(mobilityWeek.durationOfActivitiesCategory(dayIndex));
        assert(duration_act_dayCategoryIndex < DURATION_ACT_DAY_ROWS);
        const auto duration_act_dayRow = DURATION_ACT_DAY_OFFSET + duration_act_dayCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[tour_activity_typeRow * stride + a]
                + weights[main_tour_activity_typeRow * stride + a]
                + weights[is_main_tourRow * stride + a]
                + weights[num_acts_in_dayRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[duration_act_dayRow * stride + a];
        }
    }
};

using FirstTourStarttimeHistogramUtility = FirstTourStarttimeHistogramUtilityImpl<fastchoice::simd_padding>;
