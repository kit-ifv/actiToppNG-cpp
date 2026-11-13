#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 550> SecondTourStarttimeHistogramUtilityPackedWeights{
    0.0f, -0.7873f, -1.3844f, -2.9008f, -3.7108f, -5.1068f, -6.2457f, -7.5827f, -9.473f, -10.9973f, -16.781f, // 0 | BASE: 0
    0.0f, -0.4142f, -0.394f, -0.3661f, -0.5653f, -0.4709f, -0.4024f, -0.2676f, -0.2176f, -0.0474f, 0.6226f, // 1 | EMPLOYMENT: 0
    0.0f, -0.2403f, -0.1908f, -0.2562f, -0.0226f, 0.0702f, 0.00854f, 0.0502f, 0.0947f, 0.3358f, 0.4228f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, -0.00183f, 0.2334f, 0.2225f, 0.1934f, 0.3168f, 0.5544f, 0.7938f, 0.9333f, 1.1665f, 2.3771f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.6271f, 1.2664f, 1.2965f, 1.596f, 1.7847f, 1.871f, 1.8016f, 1.7688f, 1.64f, 2.7698f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0491f, 0.0957f, -0.0148f, 0.0526f, 0.0687f, 0.0352f, -0.0171f, 0.1754f, 0.1771f, 0.6197f, // 12 | DAY: 4
    0.0f, 0.5417f, 0.5479f, 0.4788f, 0.3166f, 0.2042f, 0.1728f, 0.2281f, 0.3918f, 0.4629f, 1.0371f, // 13 | DAY: 5
    0.0f, 0.9172f, 1.1703f, 0.9506f, 1.1003f, 0.8011f, 0.6307f, 0.3799f, 0.229f, 0.0221f, 0.6841f, // 14 | DAY: 6
    0.0f, -1.0809f, -0.8805f, -0.9542f, -1.6104f, -2.0691f, -2.0719f, -2.3792f, -2.6131f, -3.054f, -1.8716f, // 15 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | TOUR_ACTIVITY_TYPE: 1
    0.0f, -0.099f, -0.3697f, -0.9733f, -1.145f, -1.1951f, -1.33f, -1.6766f, -2.2274f, -2.9105f, -3.3935f, // 17 | TOUR_ACTIVITY_TYPE: 2
    0.0f, -1.0884f, 0.096f, -0.2734f, -0.6798f, -0.6898f, -0.9286f, -0.9109f, -0.9887f, -1.1669f, -0.4501f, // 18 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | TOUR_ACTIVITY_TYPE: 4
    0.0f, -1.3557f, -1.3047f, -1.2777f, -2.4652f, -3.0246f, -3.3995f, -3.1405f, -3.5776f, -4.1274f, -5.1628f, // 20 | TOUR_ACTIVITY_TYPE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | IS_MAIN_TOUR: 0
    0.0f, -0.1189f, -0.651f, -0.6122f, -0.6412f, -0.7969f, -0.9256f, -0.7917f, -0.6662f, -0.799f, -1.2257f, // 22 | IS_MAIN_TOUR: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | NUM_ACTS_IN_DAY: 0
    0.0f, 0.6457f, 0.5722f, 0.8109f, 0.8598f, 0.8775f, 1.0244f, 1.1201f, 1.1658f, 1.1751f, 0.9706f, // 24 | NUM_ACTS_IN_DAY: 1
    0.0f, 0.0297f, 0.0557f, 0.2456f, 0.1338f, 0.2346f, 0.315f, 0.3422f, 0.3503f, 0.2919f, 0.2698f, // 25 | NUM_ACTS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 | NUM_ACTS_IN_DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 | NUM_ACTS_IN_DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 | NUM_ACTS_IN_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 29 | NUM_ACTS_IN_DAY: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | NUM_TOURS_IN_DAY: 0
    0.0f, 1.5041f, 2.8204f, 3.4679f, 4.3567f, 5.2386f, 5.9295f, 6.8726f, 8.3718f, 9.8999f, 16.4723f, // 31 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.7563f, 1.2965f, 1.5442f, 2.1265f, 2.5023f, 2.8366f, 3.3104f, 4.25f, 5.0444f, 10.6655f, // 32 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 | NUM_TOURS_IN_DAY: 3
    0.0f, -1.7737f, 9.1703f, 10.7429f, 10.6929f, 10.7316f, 10.8202f, 10.7986f, 10.8361f, 10.4938f, 9.6387f, // 34 | END_OF_PREVIOUS_TOUR: 0
    0.0f, -1.7343f, -1.9908f, 9.9631f, 10.9023f, 10.9951f, 11.1444f, 11.1691f, 11.1667f, 10.6965f, 9.5722f, // 35 | END_OF_PREVIOUS_TOUR: 1
    0.0f, -1.4341f, -1.6633f, -1.0494f, 10.2811f, 11.3632f, 11.5112f, 11.6223f, 11.7308f, 11.2666f, 10.3497f, // 36 | END_OF_PREVIOUS_TOUR: 2
    0.0f, -1.4409f, -1.5827f, -0.9426f, -0.8286f, 10.9295f, 12.1905f, 12.2192f, 12.3621f, 11.9359f, 10.8413f, // 37 | END_OF_PREVIOUS_TOUR: 3
    0.0f, -1.1016f, -1.1641f, -0.5643f, -0.3816f, -0.2361f, 12.2968f, 13.3264f, 13.4433f, 12.9489f, 11.92f, // 38 | END_OF_PREVIOUS_TOUR: 4
    0.0f, -1.1494f, -1.2548f, -0.5939f, -0.4182f, -0.2688f, 0.089f, 13.2271f, 14.406f, 13.8728f, 12.8278f, // 39 | END_OF_PREVIOUS_TOUR: 5
    0.0f, -1.0206f, -0.9759f, 0.0523f, 0.1184f, 0.1661f, 0.4401f, 0.6737f, 19.8644f, 20.5109f, 19.327f, // 40 | END_OF_PREVIOUS_TOUR: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 41 | END_OF_PREVIOUS_TOUR: 7
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 42 | END_OF_PREVIOUS_TOUR: 8
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 43 | END_OF_PREVIOUS_TOUR: 9
    0.0f, 1.9719f, 2.2415f, 2.749f, 3.2673f, 3.893f, 4.1114f, 4.1908f, 4.0183f, 3.9096f, 2.8231f, // 44 | DURATION_TOUR: 0
    0.0f, 1.3971f, 1.7251f, 2.4759f, 2.8056f, 3.1499f, 3.0133f, 3.0199f, 3.3467f, 3.6745f, 2.0639f, // 45 | DURATION_TOUR: 1
    0.0f, 0.7453f, 1.2189f, 1.4411f, 1.4047f, 1.5753f, 1.7232f, 1.928f, 1.9796f, 1.7858f, 0.5044f, // 46 | DURATION_TOUR: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 47 | DURATION_TOUR: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 48 | DURATION_TOUR: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 49 | DURATION_TOUR: 5
};


inline constexpr auto SecondTourStarttimeHistogramUtilitySimdWeights = fastchoice::pad_weights<16, 11>(SecondTourStarttimeHistogramUtilityPackedWeights);

template<bool Padded>
struct SecondTourStarttimeHistogramUtilityImpl {
    static constexpr std::size_t alternative_count = 11;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 50;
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
    static constexpr std::size_t IS_MAIN_TOUR_OFFSET = 21;
    static constexpr std::size_t IS_MAIN_TOUR_ROWS = 2;
    static constexpr std::size_t NUM_ACTS_IN_DAY_OFFSET = 23;
    static constexpr std::size_t NUM_ACTS_IN_DAY_ROWS = 7;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 30;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t END_OF_PREVIOUS_TOUR_OFFSET = 34;
    static constexpr std::size_t END_OF_PREVIOUS_TOUR_ROWS = 10;
    static constexpr std::size_t DURATION_TOUR_OFFSET = 44;
    static constexpr std::size_t DURATION_TOUR_ROWS = 6;
    const float* __restrict weights =
        Padded ? SecondTourStarttimeHistogramUtilitySimdWeights.data() : SecondTourStarttimeHistogramUtilityPackedWeights.data();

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

        const auto end_of_previous_tourCategoryIndex = static_cast<std::size_t>(mobilityWeek.previousTourEndCategory(tourIndex));
        assert(end_of_previous_tourCategoryIndex < END_OF_PREVIOUS_TOUR_ROWS);
        const auto end_of_previous_tourRow = END_OF_PREVIOUS_TOUR_OFFSET + end_of_previous_tourCategoryIndex;

        const auto duration_tourCategoryIndex = static_cast<std::size_t>(mobilityWeek.durationOfTourCategory(tourIndex));
        assert(duration_tourCategoryIndex < DURATION_TOUR_ROWS);
        const auto duration_tourRow = DURATION_TOUR_OFFSET + duration_tourCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[tour_activity_typeRow * stride + a]
                + weights[is_main_tourRow * stride + a]
                + weights[num_acts_in_dayRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[end_of_previous_tourRow * stride + a]
                + weights[duration_tourRow * stride + a];
        }
    }
};

using SecondTourStarttimeHistogramUtility = SecondTourStarttimeHistogramUtilityImpl<fastchoice::simd_padding>;
