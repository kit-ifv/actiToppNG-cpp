#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"

#include <array>

inline constexpr std::array<float, 258> MainTourSuccessorAmountUtilityPackedWeights{
    0.0f, 0.5789f, 0.1936f, -0.8203f, -2.2168f, -3.6532f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0113f, 0.2043f, 0.4412f, 0.4129f, 1.3211f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.0471f, 0.1015f, 0.1765f, -0.2819f, 0.2141f, // 10 | AGE: 2
    0.0f, 0.0792f, 0.2735f, 0.4615f, 0.4303f, 0.0606f, // 11 | AGE: 3
    0.0f, 0.019f, 0.101f, 0.0616f, -0.0365f, 0.3266f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, -0.0108f, -0.1302f, -0.2589f, -0.2239f, -0.358f, // 15 | AREA: 0
    0.0f, -0.1101f, -0.2701f, -0.2546f, -0.1855f, 0.8252f, // 16 | AREA: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: 2
    0.0f, 0.0136f, 0.0763f, 0.0703f, 0.09f, -0.2729f, // 18 | HOUSEHOLD_CARS: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | COMMUTE_DISTANCE: 0
    0.0f, 0.079f, 0.1619f, 0.2061f, 0.4319f, 0.4168f, // 20 | COMMUTE_DISTANCE: 1
    0.0f, -0.0652f, -0.0894f, -0.2747f, 0.9286f, 1.2476f, // 21 | COMMUTE_DISTANCE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 24 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 25 | DAY: 3
    0.0f, 0.2256f, 0.4964f, 0.5957f, 0.6611f, 1.0038f, // 26 | DAY: 4
    0.0f, -0.2637f, -0.585f, -1.402f, -0.8942f, -0.2701f, // 27 | DAY: 5
    0.0f, -0.672f, -1.4555f, -2.718f, -3.0416f, -10.1743f, // 28 | DAY: 6
    0.0f, 0.95f, 1.011f, 0.8873f, 0.395f, 0.6101f, // 29 | MAIN_TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | MAIN_TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.4203f, 0.4252f, 0.4632f, 0.3248f, -0.3265f, // 31 | MAIN_TOUR_ACTIVITY_TYPE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 32 | MAIN_TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 | MAIN_TOUR_ACTIVITY_TYPE: 4
    0.0f, 1.4834f, 1.5312f, 1.5317f, 1.4755f, 1.9014f, // 34 | MAIN_TOUR_ACTIVITY_TYPE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 35 | PREVIOUS_DAY_ZERO_POST_TOURS: 0
    0.0f, -0.1752f, -0.3761f, -0.5696f, -0.337f, -1.2471f, // 36 | PREVIOUS_DAY_ZERO_POST_TOURS: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 37 | PREVIOUS_DAY_ONE_POST_TOUR: 0
    0.0f, -0.0343f, -0.156f, -0.3298f, -0.5268f, -0.9772f, // 38 | PREVIOUS_DAY_ONE_POST_TOUR: 1
    0.0f, -3.0086f, -5.9799f, -10.2485f, -16.9995f, -15.7495f, // 39 | AVG_NUM_TOURS: 0
    0.0f, -1.3333f, -2.5788f, -3.7658f, -4.8098f, -5.2465f, // 40 | AVG_NUM_TOURS: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 41 | AVG_NUM_TOURS: 2
    0.0f, -1.0145f, -1.5397f, -1.7337f, -1.7013f, -1.6136f // 42 | PRE_MAIN_TOUR_COUNT: 0
};


inline constexpr auto MainTourSuccessorAmountUtilitySimdWeights = fastchoice::pad_weights<8, 6>(
    MainTourSuccessorAmountUtilityPackedWeights);

template<bool Padded>
struct MainTourSuccessorAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 43;
    static constexpr std::size_t category_count = 9;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t AREA_ROWS = 3;
    static constexpr std::size_t HOUSEHOLD_CARS_OFFSET = 18;
    static constexpr std::size_t HOUSEHOLD_CARS_ROWS = 1;
    static constexpr std::size_t COMMUTE_DISTANCE_OFFSET = 19;
    static constexpr std::size_t COMMUTE_DISTANCE_ROWS = 3;
    static constexpr std::size_t DAY_OFFSET = 22;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_OFFSET = 29;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t PREVIOUS_DAY_ZERO_POST_TOURS_OFFSET = 35;
    static constexpr std::size_t PREVIOUS_DAY_ZERO_POST_TOURS_ROWS = 2;
    static constexpr std::size_t PREVIOUS_DAY_ONE_POST_TOUR_OFFSET = 37;
    static constexpr std::size_t PREVIOUS_DAY_ONE_POST_TOUR_ROWS = 2;
    static constexpr std::size_t AVG_NUM_TOURS_OFFSET = 39;
    static constexpr std::size_t AVG_NUM_TOURS_ROWS = 3;
    static constexpr std::size_t PRE_MAIN_TOUR_COUNT_OFFSET = 42;
    static constexpr std::size_t PRE_MAIN_TOUR_COUNT_ROWS = 1;
    const float *__restrict weights =
            Padded
                ? MainTourSuccessorAmountUtilitySimdWeights.data()
                : MainTourSuccessorAmountUtilityPackedWeights.data();

    void utilities(
        float *__restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine,
        const mobility::MobilityDraft &mobilityDraft,
        const mobility::DayDraft &day
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto ageCategoryIndex = static_cast<std::size_t>(person.age_category);
        assert(ageCategoryIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageCategoryIndex;

        const auto areaCategoryIndex = static_cast<std::size_t>(household.area_category);
        assert(areaCategoryIndex < AREA_ROWS);
        const auto areaRow = AREA_OFFSET + areaCategoryIndex;

        const float household_carsValue = static_cast<float>(household.numberOfCars);

        const auto commute_distanceCategoryIndex = static_cast<std::size_t>(person.commute_distance_category);
        assert(commute_distanceCategoryIndex < COMMUTE_DISTANCE_ROWS);
        const auto commute_distanceRow = COMMUTE_DISTANCE_OFFSET + commute_distanceCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(day.index);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto main_tour_activity_typeCategoryIndex = static_cast<std::size_t>(day.main_type);
        assert(main_tour_activity_typeCategoryIndex < MAIN_TOUR_ACTIVITY_TYPE_ROWS);
        const auto main_tour_activity_typeRow = MAIN_TOUR_ACTIVITY_TYPE_OFFSET + main_tour_activity_typeCategoryIndex;

        const auto previous_day_zero_post_toursCategoryIndex = (day.index > 0 &&
                                                                mobilityDraft.days[day.index - 1].successor_tours == 0);
        assert(previous_day_zero_post_toursCategoryIndex < PREVIOUS_DAY_ZERO_POST_TOURS_ROWS);
        const auto previous_day_zero_post_toursRow =
                PREVIOUS_DAY_ZERO_POST_TOURS_OFFSET + previous_day_zero_post_toursCategoryIndex;

        const auto previous_day_one_post_tourCategoryIndex = (day.index > 0 &&
                                                              mobilityDraft.days[day.index - 1].successor_tours == 1);
        assert(previous_day_one_post_tourCategoryIndex < PREVIOUS_DAY_ONE_POST_TOUR_ROWS);
        const auto previous_day_one_post_tourRow =
                PREVIOUS_DAY_ONE_POST_TOUR_OFFSET + previous_day_one_post_tourCategoryIndex;

        const auto avg_num_toursCategoryIndex = static_cast<std::size_t>((weekRoutine.averageAmountOfTours >= 1 &&
                                                                          weekRoutine.averageAmountOfTours <= 2
                                                                              ? static_cast<unsigned>(
                                                                                  weekRoutine.averageAmountOfTours - 1)
                                                                              : 2u));
        assert(avg_num_toursCategoryIndex < AVG_NUM_TOURS_ROWS);
        const auto avg_num_toursRow = AVG_NUM_TOURS_OFFSET + avg_num_toursCategoryIndex;

        const float pre_main_tour_countValue = static_cast<float>(mobilityDraft.days[day.index].predecessor_tours);


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                    weights[BASE_OFFSET * stride + a]
                    + weights[employmentRow * stride + a]
                    + weights[ageRow * stride + a]
                    + weights[areaRow * stride + a]
                    + household_carsValue * weights[HOUSEHOLD_CARS_OFFSET * stride + a]
                    + weights[commute_distanceRow * stride + a]
                    + weights[dayRow * stride + a]
                    + weights[main_tour_activity_typeRow * stride + a]
                    + weights[previous_day_zero_post_toursRow * stride + a]
                    + weights[previous_day_one_post_tourRow * stride + a]
                    + weights[avg_num_toursRow * stride + a]
                    + pre_main_tour_countValue * weights[PRE_MAIN_TOUR_COUNT_OFFSET * stride + a];
        }
    }
};

using MainTourSuccessorAmountUtility = MainTourSuccessorAmountUtilityImpl<fastchoice::simd_padding>;
