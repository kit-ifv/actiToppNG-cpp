#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"

#include <array>

inline constexpr std::array<float, 240> MainTourPrecursorAmountUtilityPackedWeights{
    0.0f, 0.763f, 0.4677f, -0.498f, -2.3133f, -3.3742f, // 0 | BASE: 0
    0.0f, -0.176f, -0.1081f, -0.0125f, -0.1058f, 0.1436f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, -0.938f, -1.2095f, -0.8478f, -1.6217f, -8.9737f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.0047f, 0.2807f, 0.6538f, 0.8452f, 1.7751f, // 10 | AGE: 2
    0.0f, -0.0107f, 0.1175f, 0.5881f, 0.9128f, 1.4184f, // 11 | AGE: 3
    0.0f, 0.0557f, 0.1013f, 0.3034f, 0.4848f, 1.3157f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | GENDER: 0
    0.0f, 0.1119f, 0.2344f, 0.3343f, 0.4994f, 0.3232f, // 16 | GENDER: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | COMMUTE_DISTANCE: 0
    0.0f, 0.0946f, 0.0773f, 0.1524f, 0.5226f, 0.0508f, // 18 | COMMUTE_DISTANCE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | COMMUTE_DISTANCE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 24 | DAY: 4
    0.0f, 0.1418f, -0.0442f, -0.2036f, -0.1871f, -0.1417f, // 25 | DAY: 5
    0.0f, -0.9393f, -1.8903f, -2.555f, -3.3593f, -2.8644f, // 26 | DAY: 6
    0.0f, -1.6877f, -2.4572f, -2.9908f, -3.2268f, -3.4376f, // 27 | MAIN_TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 | MAIN_TOUR_ACTIVITY_TYPE: 1
    0.0f, -0.9099f, -1.4774f, -1.9111f, -1.8705f, -2.5762f, // 29 | MAIN_TOUR_ACTIVITY_TYPE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | MAIN_TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 31 | MAIN_TOUR_ACTIVITY_TYPE: 4
    0.0f, -2.5719f, -3.3469f, -4.6668f, -2.8818f, -11.8487f, // 32 | MAIN_TOUR_ACTIVITY_TYPE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 | PREVIOUS_DAY_ZERO_PRE_TOURS: 0
    0.0f, -0.3108f, -0.3532f, -0.4455f, -0.1075f, -0.8014f, // 34 | PREVIOUS_DAY_ZERO_PRE_TOURS: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 35 | PREVIOUS_DAY_ONE_PRE_TOUR: 0
    0.0f, 0.1726f, -0.0819f, -0.2092f, -0.2115f, -0.8141f, // 36 | PREVIOUS_DAY_ONE_PRE_TOUR: 1
    0.0f, -2.1886f, -4.7503f, -7.57f, -16.4474f, -16.1372f, // 37 | AVG_NUM_TOURS: 0
    0.0f, -0.8743f, -1.7349f, -2.7737f, -3.4787f, -4.3569f, // 38 | AVG_NUM_TOURS: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 39 | AVG_NUM_TOURS: 2
};


inline constexpr auto MainTourPrecursorAmountUtilitySimdWeights = fastchoice::pad_weights<8, 6>(MainTourPrecursorAmountUtilityPackedWeights);

template<bool Padded>
struct MainTourPrecursorAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 40;
    static constexpr std::size_t category_count = 9;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t GENDER_OFFSET = 15;
    static constexpr std::size_t GENDER_ROWS = 2;
    static constexpr std::size_t COMMUTE_DISTANCE_OFFSET = 17;
    static constexpr std::size_t COMMUTE_DISTANCE_ROWS = 3;
    static constexpr std::size_t DAY_OFFSET = 20;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_OFFSET = 27;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t PREVIOUS_DAY_ZERO_PRE_TOURS_OFFSET = 33;
    static constexpr std::size_t PREVIOUS_DAY_ZERO_PRE_TOURS_ROWS = 2;
    static constexpr std::size_t PREVIOUS_DAY_ONE_PRE_TOUR_OFFSET = 35;
    static constexpr std::size_t PREVIOUS_DAY_ONE_PRE_TOUR_ROWS = 2;
    static constexpr std::size_t AVG_NUM_TOURS_OFFSET = 37;
    static constexpr std::size_t AVG_NUM_TOURS_ROWS = 3;
    const float* __restrict weights =
        Padded ? MainTourPrecursorAmountUtilitySimdWeights.data() : MainTourPrecursorAmountUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto ageCategoryIndex = static_cast<std::size_t>(person.age_category);
        assert(ageCategoryIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageCategoryIndex;

        const auto genderCategoryIndex = person.gender == Gender::MALE;
        assert(genderCategoryIndex < GENDER_ROWS);
        const auto genderRow = GENDER_OFFSET + genderCategoryIndex;

        const auto commute_distanceCategoryIndex = static_cast<std::size_t>(person.commute_distance_category);
        assert(commute_distanceCategoryIndex < COMMUTE_DISTANCE_ROWS);
        const auto commute_distanceRow = COMMUTE_DISTANCE_OFFSET + commute_distanceCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto main_tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[mobilityWeek.days[dayIndex].main_tour].purpose);
        assert(main_tour_activity_typeCategoryIndex < MAIN_TOUR_ACTIVITY_TYPE_ROWS);
        const auto main_tour_activity_typeRow = MAIN_TOUR_ACTIVITY_TYPE_OFFSET + main_tour_activity_typeCategoryIndex;

        const auto previous_day_zero_pre_toursCategoryIndex = (dayIndex == 0 ||
        !mobilityWeek.days[dayIndex - 1].mobile() ||
        mobilityWeek.days[dayIndex - 1].main_tour ==
            mobilityWeek.days[dayIndex - 1].tours.begin);
        assert(previous_day_zero_pre_toursCategoryIndex < PREVIOUS_DAY_ZERO_PRE_TOURS_ROWS);
        const auto previous_day_zero_pre_toursRow = PREVIOUS_DAY_ZERO_PRE_TOURS_OFFSET + previous_day_zero_pre_toursCategoryIndex;

        const auto previous_day_one_pre_tourCategoryIndex = (dayIndex > 0 &&
        mobilityWeek.days[dayIndex - 1].mobile() &&
        mobilityWeek.days[dayIndex - 1].main_tour ==
            mobilityWeek.days[dayIndex - 1].tours.begin + 1);
        assert(previous_day_one_pre_tourCategoryIndex < PREVIOUS_DAY_ONE_PRE_TOUR_ROWS);
        const auto previous_day_one_pre_tourRow = PREVIOUS_DAY_ONE_PRE_TOUR_OFFSET + previous_day_one_pre_tourCategoryIndex;

        const auto avg_num_toursCategoryIndex = static_cast<std::size_t>((weekRoutine.averageAmountOfTours >= 1 &&
        weekRoutine.averageAmountOfTours <= 2
        ? static_cast<unsigned>(weekRoutine.averageAmountOfTours - 1)
        : 2u));
        assert(avg_num_toursCategoryIndex < AVG_NUM_TOURS_ROWS);
        const auto avg_num_toursRow = AVG_NUM_TOURS_OFFSET + avg_num_toursCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[genderRow * stride + a]
                + weights[commute_distanceRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[main_tour_activity_typeRow * stride + a]
                + weights[previous_day_zero_pre_toursRow * stride + a]
                + weights[previous_day_one_pre_tourRow * stride + a]
                + weights[avg_num_toursRow * stride + a];
        }
    }
};

using MainTourPrecursorAmountUtility = MainTourPrecursorAmountUtilityImpl<fastchoice::simd_padding>;
