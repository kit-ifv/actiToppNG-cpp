//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_MAINACTIVITY_UTILITY_HPP
#define FASTCHOICEMODEL_MAINACTIVITY_UTILITY_HPP
#include <cwchar>

#include "week_routine.hpp"
//
// Alternatives (columns) are ordered by ActivityType:
//   col 0 WORK, col 1 LEISURE, col 2 SHOPPING, col 3 TRANSPORT,
//   col 4 HOME (reference option, utility 0), col 5 EDUCATION.
// The source table's Kotlin column order (HOME, WORK, EDUCATION, LEISURE,
// SHOPPING, TRANSPORT) has been reordered accordingly.
//
// NOTE: the Kotlin model multiplies the WORK/EDUCATION utilities by 1.3 under
// certain employment/standard-working-day conditions. This factor is applied
// by an external step and is intentionally NOT part of this table/utility.
//
inline constexpr std::array<float, 34 * 6> mainActivityWeights = {
    0.0f, -2.0857f, 3.3805f, 2.0037f, -0.5374f, 1.9943f, // 0 base,
    0.0f, -0.1152f, 0.000393f, 0.0729f, 0.6741f, -0.0312f, // 1 employment FULLTIME,
    0.0f, -0.2732f, 0.0385f, -0.039f, 0.752f, -0.015f, // 2 employment ANY_PARTTIME,
    0.0f, 0.2275f, -0.00451f, 0.055f, 0.1923f, -0.0105f, // 3 employment NOT_EARNING,
    0.0f, 1.0611f, -0.0696f, 0.2911f, 0.6364f, 0.1044f, // 4 employment VOCATIONAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED (Kotlin ordinal 6 -> else -> 0.0),
    0.0f, 0.573f, -0.1266f, 0.1582f, 0.3334f, 0.028f, // 6 employment STUDENT,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER (DEFINITELY_UNKNOWN -> else -> 0.0),
    0.0f, -0.00777f, 0.0364f, -0.1479f, 0.0157f, 0.0319f, // 18 amountOfYouths (numMinorsBelow18),
    0.0f, -0.3606f, 0.0477f, -0.1548f, -0.3172f, 0.00941f, // 19 has5WorkingDays (amountOfWorkingDays == 5),
    0.0f, -0.2815f, 0.0109f, -0.3484f, 0.5653f, -0.0548f, // 20 has5EducationDays (amountOfEducationDays == 5),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 weekday MONDAY (reference),
    0.0f, 0.2964f, -0.0684f, 0.0244f, 0.2455f, 0.1002f, // 22 weekday TUESDAY,
    0.0f, 0.1432f, -0.0216f, 0.1071f, 0.2724f, 0.2222f, // 23 weekday WEDNESDAY,
    0.0f, 0.1816f, 0.1976f, 0.2112f, 0.3519f, 0.317f, // 24 weekday THURSDAY,
    0.0f, -0.1789f, 0.2751f, 0.2118f, -0.0849f, 0.3957f, // 25 weekday FRIDAY,
    0.0f, -6.5275f, -0.4959f, -1.0866f, -4.2897f, 0.1398f, // 26 weekday SATURDAY,
    0.0f, -8.4008f, -3.4272f, -1.8189f, -6.0544f, -0.3538f, // 27 weekday SUNDAY,
    0.0f, 0.3398f, -0.2604f, -0.2783f, 1.1204f, -0.1783f, // 28 amountOfWorkingDays,
    0.0f, 1.555f, -0.3485f, -0.2864f, 0.116f, -0.2711f, // 29 amountOfEducationDays,
    0.0f, 0.0524f, -0.2464f, -0.2315f, 0.0258f, 0.3393f, // 30 amountOfLeisureDays,
    0.0f, -0.00581f, 0.2289f, -0.2012f, -0.00111f, -0.0681f, // 31 amountOfShoppingDays,
    0.0f, -0.00406f, -0.0602f, 0.599f, 0.0311f, -0.0126f, // 32 amountOfTransportDays (amountOfServiceDays),
    0.0f, -0.8921f, -1.2861f, -1.4004f, -1.0048f, -1.155f, // 33 amountOfImmobileDays,
};
struct MainActivityUtility {
    static constexpr std::size_t alternative_count = 6;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t YOUTHS_ROW = 8;
    static constexpr std::size_t HAS_5_WORKDAYS_ROW = 9;
    static constexpr std::size_t HAS_5_EDUDAYS_ROW = 10;
    static constexpr std::size_t WEEKDAY_OFFSET = 11;
    static constexpr std::size_t WORKDAY_ROW = 18;
    static constexpr std::size_t EDUCATIONDAY_ROW = 19;
    static constexpr std::size_t LEISUREDAY_ROW = 20;
    static constexpr std::size_t SHOPPINGDAY_ROW = 21;
    static constexpr std::size_t TRANSPORTDAY_ROW = 22;
    static constexpr std::size_t IMMOBILEDAY_ROW = 23;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine,
        const Weekday weekday
    ) const {
                constexpr std::size_t N = alternative_count;

        const auto employment_category =
                static_cast<std::size_t>(person.employment_category);
        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t weekdayRow = WEEKDAY_OFFSET + static_cast<std::size_t>(weekday);

        const float amountYouths =
                static_cast<float>(household.numMinorsBelow18);
        const float has5WorkingDays =
                weekRoutine.amountOfWorkingDays == 5 ? 1.0f : 0.0f;
        const float has5EducationDays =
                weekRoutine.amountOfEducationDays == 5 ? 1.0f : 0.0f;

        const int amount_workdays = weekRoutine.amountOfWorkingDays;
        const int amount_educationdays = weekRoutine.amountOfEducationDays;
        const int amount_leisuredays = weekRoutine.amountOfLeisureDays;
        const int amount_shoppingdays = weekRoutine.amountOfShoppingDays;
        const int amount_transportsdays = weekRoutine.amountOfServiceDays;
        const int amount_immobiledays = weekRoutine.amountOfImmobileDays;

        for (std::size_t a = 0; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + amountYouths * weights[YOUTHS_ROW * N + a]
                    + has5WorkingDays * weights[HAS_5_WORKDAYS_ROW * N + a]
                    + has5EducationDays * weights[HAS_5_EDUDAYS_ROW * N + a]
                    + weights[weekdayRow * N + a]
                    + amount_workdays * weights[WORKDAY_ROW * N + a]
                    + amount_educationdays * weights[EDUCATIONDAY_ROW * N + a]
                    + amount_leisuredays * weights[LEISUREDAY_ROW * N + a]
                    + amount_shoppingdays * weights[SHOPPINGDAY_ROW * N + a]
                    + amount_transportsdays * weights[TRANSPORTDAY_ROW * N + a]
                    + amount_immobiledays * weights[IMMOBILEDAY_ROW * N + a]
            ;
        }
        // HOME (ActivityType::HOME = 4) is the reference option; its column in
        // every row is 0, so out[4] evaluates to 0 as required by
        // option(ActivityType.HOME) { 0.0 }.
        out[static_cast<std::size_t>(ActivityType::HOME)] = 0.0f;
    }

};
#endif //FASTCHOICEMODEL_MAINACTIVITY_UTILITY_HPP