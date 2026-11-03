//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_MAIN_TOUR_SUCCESSOR_AMOUNT_UTILITY_HPP
#define FASTCHOICEMODEL_MAIN_TOUR_SUCCESSOR_AMOUNT_UTILITY_HPP

#include <array>
#include <cstddef>

#include "week_routine.hpp"
#include "activity_type.hpp"
#include "commute_distance.hpp"

// Options are 0..5 (Kotlin: option(0) = 0.0, options 1..5).
// Column c of a row corresponds to option c;
// out[0] is option 0 and is always 0, out[1..5] are options 1..5.
inline constexpr std::array<float, 40 * 6> mainTourSuccessorAmountWeights = {
    0.0f, 0.5789f, 0.1936f, -0.8203f, -2.2168f, -3.6532f, // 0 base,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 employment FULLTIME (else -> 0.0),
    0.0f, 0.0113f, 0.2043f, 0.4412f, 0.4129f, 1.3211f, // 2 employment ANY_PARTTIME,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 employment NOT_EARNING (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 employment VOCATIONAL (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 employment STUDENT (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER (else -> 0.0),
    0.0f, 0.95f, 1.011f, 0.8873f, 0.395f, 0.6101f, // 8 mainActivity WORK,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 mainActivity LEISURE (else -> 0.0),
    0.0f, 0.4203f, 0.4252f, 0.4632f, 0.3248f, -0.3265f, // 10 mainActivity SHOPPING,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 mainActivity TRANSPORT (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 mainActivity HOME (else -> 0.0),
    0.0f, 1.4834f, 1.5312f, 1.5317f, 1.4755f, 1.9014f, // 13 mainActivity EDUCATION,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 weekday MONDAY (else -> 0.0, reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 weekday TUESDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 weekday WEDNESDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 weekday THURSDAY (else -> 0.0),
    0.0f, 0.2256f, 0.4964f, 0.5957f, 0.6611f, 1.0038f, // 18 weekday FRIDAY,
    0.0f, -0.2637f, -0.585f, -1.402f, -0.8942f, -0.2701f, // 19 weekday SATURDAY,
    0.0f, -0.672f, -1.4555f, -2.718f, -3.0416f, -10.1743f, // 20 weekday SUNDAY,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 age 10To17 (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 age 18To25 (else -> 0.0),
    0.0f, 0.0471f, 0.1015f, 0.1765f, -0.2819f, 0.2141f, // 23 age 26To35,
    0.0f, 0.0792f, 0.2735f, 0.4615f, 0.4303f, 0.0606f, // 24 age 36To50,
    0.0f, 0.019f, 0.101f, 0.0616f, -0.0365f, 0.3266f, // 25 age 51to60,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 age 61to70 (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 age OTHER (else -> 0.0),
    0.0f, -0.0108f, -0.1302f, -0.2589f, -0.2239f, -0.358f, // 28 area CONURBATION,
    0.0f, -0.1101f, -0.2701f, -0.2546f, -0.1855f, 0.8252f, // 29 area RURAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 area OTHER (else -> 0.0),
    0.0f, 0.0136f, 0.0763f, 0.0703f, 0.09f, -0.2729f, // 31 amountOfPKW (household.numberOfCars),
    0.0f, -1.0145f, -1.5397f, -1.7337f, -1.7013f, -1.6136f, // 32 amountOfToursBeforeMainAct,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 commute UNKNOWN (else -> 0.0),
    0.0f, 0.079f, 0.1619f, 0.2061f, 0.4319f, 0.4168f, // 34 commute IN_0_TO_5KM,
    0.0f, -0.0652f, -0.0894f, -0.2747f, 0.9286f, 1.2476f, // 35 commute OVER_50KM,
    0.0f, -3.0086f, -5.9799f, -10.2485f, -16.9995f, -15.7495f, // 36 averageAmountOfToursIs1,
    0.0f, -1.3333f, -2.5788f, -3.7658f, -4.8098f, -5.2465f, // 37 averageAmountOfToursIs2,
    0.0f, -0.1752f, -0.3761f, -0.5696f, -0.337f, -1.2471f, // 38 previousDayHas0TourAfterMainAct,
    0.0f, -0.0343f, -0.156f, -0.3298f, -0.5268f, -0.9772f, // 39 previousDayHas1TourAfterMainAct,
};

struct MainTourSuccessorAmountUtility {
    static constexpr std::size_t alternative_count = 6;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t MAIN_ACTIVITY_OFFSET = 8;
    static constexpr std::size_t WEEKDAY_OFFSET = 14;
    static constexpr std::size_t AGE_OFFSET = 21;
    static constexpr std::size_t AREA_OFFSET = 28;
    static constexpr std::size_t PKW_ROW = 31;
    static constexpr std::size_t TOURS_BEFORE_ROW = 32;
    static constexpr std::size_t COMMUTE_OFFSET = 33;
    static constexpr std::size_t TOURS_IS_1_ROW = 36;
    static constexpr std::size_t TOURS_IS_2_ROW = 37;
    static constexpr std::size_t PREV_DAY_0_AFTER_ROW = 38;
    static constexpr std::size_t PREV_DAY_1_AFTER_ROW = 39;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine,
        const Weekday weekday,
        const ActivityType dayMainActivity,
        const int amountOfBeforeTours,
        const int previousDayNumAftertour
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto employment_category =
                static_cast<std::size_t>(person.employment_category);
        const auto age_category =
                static_cast<std::size_t>(person.age_category);
        const auto area_category =
                static_cast<std::size_t>(household.area_category);
        const auto commute_category =
                static_cast<std::size_t>(commuteDistanceCategory(person));

        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t mainActRow = MAIN_ACTIVITY_OFFSET + static_cast<std::size_t>(dayMainActivity);
        const std::size_t weekdayRow = WEEKDAY_OFFSET + static_cast<std::size_t>(weekday);
        const std::size_t ageRow = AGE_OFFSET + age_category;
        const std::size_t areaRow = AREA_OFFSET + area_category;
        const std::size_t commuteRow = COMMUTE_OFFSET + commute_category;

        const float amountPKW =
                static_cast<float>(household.numberOfCars);
        const float toursIs1 =
                weekRoutine.averageAmountOfTours == 1 ? 1.0f : 0.0f;
        const float toursIs2 =
                weekRoutine.averageAmountOfTours == 2 ? 1.0f : 0.0f;
        const float prevDay0 =
                previousDayNumAftertour == 0 ? 1.0f : 0.0f;
        const float prevDay1 =
                previousDayNumAftertour == 1 ? 1.0f : 0.0f;

        out[0] = 0.0f; // option 0 (Kotlin: option(0) { 0.0 })
        for (std::size_t a = 1; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[mainActRow * N + a]
                    + weights[weekdayRow * N + a]
                    + weights[ageRow * N + a]
                    + weights[areaRow * N + a]
                    + amountPKW * weights[PKW_ROW * N + a]
                    + amountOfBeforeTours * weights[TOURS_BEFORE_ROW * N + a]
                    + weights[commuteRow * N + a]
                    + toursIs1 * weights[TOURS_IS_1_ROW * N + a]
                    + toursIs2 * weights[TOURS_IS_2_ROW * N + a]
                    + prevDay0 * weights[PREV_DAY_0_AFTER_ROW * N + a]
                    + prevDay1 * weights[PREV_DAY_1_AFTER_ROW * N + a]
            ;
        }
    }
};

#endif //FASTCHOICEMODEL_MAIN_TOUR_SUCCESSOR_AMOUNT_UTILITY_HPP