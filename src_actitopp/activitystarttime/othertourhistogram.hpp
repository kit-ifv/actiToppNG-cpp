#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 320> OtherTourStarttimeHistogramUtilityPackedWeights{
    0.0f, 0.1341f, 0.7663f, 2.1946f, 3.5931f, 4.944f, 5.7805f, 7.9486f, 8.5418f, 10.3029f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, -0.1914f, -0.3158f, -0.4226f, -0.5512f, -0.5697f, -0.3354f, -0.1837f, -0.2768f, -0.1271f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | IS_MAIN_TOUR: 0
    0.0f, 0.2231f, 0.3158f, 0.4874f, 0.5254f, 0.4227f, 0.4657f, 0.2789f, 0.5739f, 0.3539f, // 9 | IS_MAIN_TOUR: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | TOUR_NUMBER: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | TOUR_NUMBER: 1
    0.0f, -0.1791f, -0.1153f, -0.3799f, -0.7836f, -1.2009f, -1.4793f, -1.9178f, -2.0759f, -2.3772f, // 12 | TOUR_NUMBER: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | TOUR_NUMBER: 3
    0.0f, 0.2911f, 0.7256f, 0.8749f, 0.8715f, 0.7826f, 0.6373f, 0.5122f, 0.28f, -0.3623f, // 14 | END_OF_PREVIOUS_TOUR: 0
    0.0f, 0.4526f, 0.3542f, 0.614f, 0.4369f, 0.1992f, 0.0584f, -0.0547f, -0.5576f, -1.51f, // 15 | END_OF_PREVIOUS_TOUR: 1
    0.0f, 0.1986f, 0.3405f, 0.3411f, -0.0672f, -0.2245f, -0.4015f, -1.0027f, -2.1032f, -2.3839f, // 16 | END_OF_PREVIOUS_TOUR: 2
    0.0f, 0.2343f, 0.2213f, 0.2169f, -0.1903f, -0.4709f, -0.9397f, -2.1441f, -2.1594f, -3.9647f, // 17 | END_OF_PREVIOUS_TOUR: 3
    0.0f, 0.3217f, 0.2167f, 0.1062f, -0.2464f, -0.7989f, -2.133f, -2.1177f, -3.0717f, -5.0565f, // 18 | END_OF_PREVIOUS_TOUR: 4
    0.0f, 0.0876f, -0.0544f, -0.0207f, -0.7211f, -1.9341f, -2.298f, -3.0222f, -3.6574f, -16.151f, // 19 | END_OF_PREVIOUS_TOUR: 5
    0.0f, 0.234f, 0.202f, -0.1354f, -1.6022f, -1.7732f, -2.1788f, -3.8269f, -15.7913f, -16.2502f, // 20 | END_OF_PREVIOUS_TOUR: 6
    0.0f, 0.0499f, -0.316f, -0.9052f, -1.6536f, -2.17f, -4.1258f, -16.1005f, -16.2651f, -16.7455f, // 21 | END_OF_PREVIOUS_TOUR: 7
    0.0f, -0.4339f, -0.6955f, -0.9155f, -2.1438f, -3.8093f, -16.347f, -16.4818f, -16.6469f, -17.191f, // 22 | END_OF_PREVIOUS_TOUR: 8
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | END_OF_PREVIOUS_TOUR: 9
    0.0f, 0.0751f, 0.1616f, 0.1581f, 0.0182f, -0.0597f, -0.2354f, -0.2285f, -0.0593f, -0.0609f, // 24 | DURATION_ACT_DAY: 0
    0.0f, 0.1291f, 0.1545f, 0.0951f, -0.0452f, -0.2767f, -0.4066f, -0.603f, -0.6588f, -1.0828f, // 25 | DURATION_ACT_DAY: 1
    0.0f, 0.1472f, 0.0872f, -0.0283f, -0.2601f, -0.4731f, -0.6907f, -1.2784f, -1.8302f, -2.0661f, // 26 | DURATION_ACT_DAY: 2
    0.0f, 0.0363f, 0.1258f, 0.0693f, -0.2742f, -0.5696f, -0.9211f, -1.1118f, -1.0646f, -0.7366f, // 27 | DURATION_ACT_DAY: 3
    0.0f, 0.175f, 0.1627f, -0.044f, -0.4756f, -0.6048f, -0.8866f, -2.4201f, -1.625f, -0.8548f, // 28 | DURATION_ACT_DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 29 | DURATION_ACT_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | DURATION_ACT_DAY: 6
    0.0f, -0.0952f, -0.1568f, -0.3771f, -0.6532f, -0.9387f, -1.1594f, -1.7531f, -2.0416f, -2.3914f // 31 | TOUR_COUNT_DAY: 0
};


inline constexpr auto OtherTourStarttimeHistogramUtilitySimdWeights = fastchoice::pad_weights<16, 10>(OtherTourStarttimeHistogramUtilityPackedWeights);

template<bool Padded>
struct OtherTourStarttimeHistogramUtilityImpl {
    static constexpr std::size_t alternative_count = 10;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 32;
    static constexpr std::size_t category_count = 5;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t IS_MAIN_TOUR_OFFSET = 8;
    static constexpr std::size_t IS_MAIN_TOUR_ROWS = 2;
    static constexpr std::size_t TOUR_NUMBER_OFFSET = 10;
    static constexpr std::size_t TOUR_NUMBER_ROWS = 4;
    static constexpr std::size_t END_OF_PREVIOUS_TOUR_OFFSET = 14;
    static constexpr std::size_t END_OF_PREVIOUS_TOUR_ROWS = 10;
    static constexpr std::size_t DURATION_ACT_DAY_OFFSET = 24;
    static constexpr std::size_t DURATION_ACT_DAY_ROWS = 7;
    static constexpr std::size_t TOUR_COUNT_DAY_OFFSET = 31;
    static constexpr std::size_t TOUR_COUNT_DAY_ROWS = 1;
    const float* __restrict weights =
        Padded ? OtherTourStarttimeHistogramUtilitySimdWeights.data() : OtherTourStarttimeHistogramUtilityPackedWeights.data();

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

        const auto is_main_tourCategoryIndex = tourIndex == mobilityWeek.days[dayIndex].main_tour;
        assert(is_main_tourCategoryIndex < IS_MAIN_TOUR_ROWS);
        const auto is_main_tourRow = IS_MAIN_TOUR_OFFSET + is_main_tourCategoryIndex;

        const auto tour_numberCategoryIndex = static_cast<std::size_t>((mobilityWeek.tours[tourIndex].ordinal < 3
        ? mobilityWeek.tours[tourIndex].ordinal : 3u));
        assert(tour_numberCategoryIndex < TOUR_NUMBER_ROWS);
        const auto tour_numberRow = TOUR_NUMBER_OFFSET + tour_numberCategoryIndex;

        const auto end_of_previous_tourCategoryIndex = static_cast<std::size_t>(mobilityWeek.previousTourEndCategory(tourIndex));
        assert(end_of_previous_tourCategoryIndex < END_OF_PREVIOUS_TOUR_ROWS);
        const auto end_of_previous_tourRow = END_OF_PREVIOUS_TOUR_OFFSET + end_of_previous_tourCategoryIndex;

        const auto duration_act_dayCategoryIndex = static_cast<std::size_t>(mobilityWeek.durationOfActivitiesCategory(dayIndex));
        assert(duration_act_dayCategoryIndex < DURATION_ACT_DAY_ROWS);
        const auto duration_act_dayRow = DURATION_ACT_DAY_OFFSET + duration_act_dayCategoryIndex;

        const float tour_count_dayValue = static_cast<float>(mobilityWeek.days[dayIndex].tours.size());


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[is_main_tourRow * stride + a]
                + weights[tour_numberRow * stride + a]
                + weights[end_of_previous_tourRow * stride + a]
                + weights[duration_act_dayRow * stride + a]
                + tour_count_dayValue * weights[TOUR_COUNT_DAY_OFFSET * stride + a];
        }
    }
};

using OtherTourStarttimeHistogramUtility = OtherTourStarttimeHistogramUtilityImpl<fastchoice::simd_padding>;
