//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_SIDE_TOUR_MAIN_ACTIVITY_UTILITY_HPP
#define FASTCHOICEMODEL_SIDE_TOUR_MAIN_ACTIVITY_UTILITY_HPP

#include <array>
#include <cstddef>

#include "week_routine.hpp"
#include "activity_type.hpp"

//
// Alternatives (columns) follow the OLD Kotlin ActivityType ordering of the
// out-of-home activities, with LEISURE as the zero reference:
//   col 0 LEISURE (reference, utility 0), col 1 WORK, col 2 EDUCATION,
//   col 3 SHOPPING, col 4 TRANSPORT.
//
// The mainTour* block (rows 8-13) is also laid out in OLD Kotlin ordering:
//   HOME=0, WORK=1, EDUCATION=2, LEISURE=3, SHOPPING=4, TRANSPORT=5.
// utilities() takes the new-ordered ActivityType and maps it via kNewToOld.
//
inline constexpr std::array<float, 38 * 5> sideTourMainActivityWeights = {
    0.0f, -2.5271f, -0.5772f, -0.3648f, -1.7501f, // 0 base,
    0.0f, 0.5f, 0.0428f, 0.4146f, -0.9697f, // 1 employment FULLTIME,
    0.0f, 0.4529f, -0.0041f, 0.5462f, -1.3653f, // 2 employment ANY_PARTTIME,
    0.0f, -0.1959f, 0.0147f, 0.5708f, -0.1735f, // 3 employment NOT_EARNING,
    0.0f, -0.6008f, -0.2357f, 0.0648f, -0.3361f, // 4 employment VOCATIONAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED (else -> 0.0),
    0.0f, -0.7283f, -0.2806f, 0.0453f, -0.7533f, // 6 employment STUDENT,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 mainTour HOME (old ordinal 0, else -> 0.0),
    0.0f, 0.7486f, -0.4049f, -0.2881f, 1.1157f, // 9 mainTour WORK,
    0.0f, 0.4766f, -0.3622f, -0.7766f, 0.7885f, // 10 mainTour EDUCATION,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 mainTour LEISURE (old ordinal 3, else -> 0.0),
    0.0f, 0.3754f, 0.1575f, 0.6828f, 0.1578f, // 12 mainTour SHOPPING,
    0.0f, 0.1499f, 0.2327f, 0.768f, -0.1555f, // 13 mainTour TRANSPORT,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 weekday MONDAY (else -> 0.0, reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 weekday TUESDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 weekday WEDNESDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 weekday THURSDAY (else -> 0.0),
    0.0f, -0.7106f, 0.0797f, -0.0518f, -0.5263f, // 18 weekday FRIDAY,
    0.0f, -3.0991f, -0.0465f, -0.996f, -1.3667f, // 19 weekday SATURDAY,
    0.0f, -3.6256f, -2.0657f, -1.2149f, -1.9997f, // 20 weekday SUNDAY,
    0.0f, 1.9136f, 1.1478f, 0.1461f, 0.8812f, // 21 tourIndex 0 (firstTourOfDay),
    0.0f, 0.6323f, 0.8921f, 0.1155f, 0.4393f, // 22 tourIndex 1 (secondTourOfDay),
    0.0f, 0.1368f, 0.2871f, 0.0808f, 0.1969f, // 23 tourIndex 2 (thirdTourOfDay),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 24 tourIndex >= 3 (else -> 0.0),
    0.0f, 0.2895f, 0.6183f, 0.6063f, 0.9663f, // 25 beforeMainTour,
    0.0f, -0.0728f, -0.2003f, 0.0342f, -18.317f, // 26 workDays == 0 (noWorkDays),
    0.0f, -0.2758f, -0.115f, 0.0996f, -0.9385f, // 27 workDays == 1 (oneWorkDay),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 workDays >= 2 (else -> 0.0),
    0.0f, -18.0594f, -0.0225f, -0.0521f, -0.4234f, // 29 educationDays == 0 (noEducationDays),
    0.0f, -0.7765f, -0.1458f, -0.2836f, -0.305f, // 30 educationDays == 1 (oneEducationDay),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 31 educationDays >= 2 (else -> 0.0),
    0.0f, -0.34f, -18.7611f, 0.3509f, 0.2598f, // 32 shoppingDays == 0 (noShoppingDays),
    0.0f, -0.1335f, -1.1941f, 0.1898f, 0.1728f, // 33 shoppingDays == 1 (oneShoppingDay),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 34 shoppingDays >= 2 (else -> 0.0),
    0.0f, 0.1226f, -0.0929f, -16.9907f, -0.0111f, // 35 serviceDays == 0 (noTransportDays),
    0.0f, 0.1842f, -0.0387f, -1.3796f, 0.0593f, // 36 serviceDays == 1 (oneTransportDay),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 37 serviceDays >= 2 (else -> 0.0),
};

struct SideTourMainActivityUtility {
    static constexpr std::size_t alternative_count = 5;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t MAIN_TOUR_OFFSET = 8;   // rows ordered by OLD Kotlin ordinal
    static constexpr std::size_t WEEKDAY_OFFSET = 14;
    static constexpr std::size_t TOUR_INDEX_OFFSET = 21; // rows 21..24, index clamped at 3
    static constexpr std::size_t BEFORE_MAIN_TOUR_ROW = 25;
    static constexpr std::size_t WORKDAYS_OFFSET = 26;   // rows 26..28, count clamped at 2
    static constexpr std::size_t EDUCATIONDAYS_OFFSET = 29;
    static constexpr std::size_t SHOPPINGDAYS_OFFSET = 32;
    static constexpr std::size_t SERVICEDAYS_OFFSET = 35;

    // Maps new-ordered ActivityType (WORK, LEISURE, SHOPPING, TRANSPORT, HOME,
    // EDUCATION) to the OLD Kotlin ordinal (HOME=0, WORK=1, EDUCATION=2,
    // LEISURE=3, SHOPPING=4, TRANSPORT=5) used by the mainTour block.
    static constexpr std::size_t kNewToOld[6] = {1, 3, 4, 5, 0, 2};

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine,
        const Weekday weekday,
        const ActivityType dayMainActivity,
        const int tourIndexOfDay,
        const bool isBeforeMainTour
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto employment_category =
                static_cast<std::size_t>(person.employment_category);
        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t mainTourRow =
                MAIN_TOUR_OFFSET + kNewToOld[static_cast<std::size_t>(dayMainActivity)];
        const std::size_t weekdayRow = WEEKDAY_OFFSET + static_cast<std::size_t>(weekday);

        // when(tourIndexOfDay) { 0,1,2 -> ..., else -> 0.0 }
        const std::size_t tourIndexRow =
                TOUR_INDEX_OFFSET + static_cast<std::size_t>(
                        tourIndexOfDay < 0 ? 0 : (tourIndexOfDay > 3 ? 3 : tourIndexOfDay));

        const float beforeMainTour = isBeforeMainTour ? 1.0f : 0.0f;

        // when(amountOf*Days) { 0 -> no*, 1 -> one*, else -> 0.0 }
        const auto clamp2 = [](int v) {
            return static_cast<std::size_t>(v < 0 ? 0 : (v > 2 ? 2 : v));
        };
        const std::size_t workDaysRow = WORKDAYS_OFFSET + clamp2(weekRoutine.amountOfWorkingDays);
        const std::size_t educationDaysRow = EDUCATIONDAYS_OFFSET + clamp2(weekRoutine.amountOfEducationDays);
        const std::size_t shoppingDaysRow = SHOPPINGDAYS_OFFSET + clamp2(weekRoutine.amountOfShoppingDays);
        const std::size_t serviceDaysRow = SERVICEDAYS_OFFSET + clamp2(weekRoutine.amountOfServiceDays);

        out[0] = 0.0f; // LEISURE reference option
        for (std::size_t a = 1; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[mainTourRow * N + a]
                    + weights[weekdayRow * N + a]
                    + weights[tourIndexRow * N + a]
                    + beforeMainTour * weights[BEFORE_MAIN_TOUR_ROW * N + a]
                    + weights[workDaysRow * N + a]
                    + weights[educationDaysRow * N + a]
                    + weights[shoppingDaysRow * N + a]
                    + weights[serviceDaysRow * N + a]
            ;
        }
    }
};

#endif //FASTCHOICEMODEL_SIDE_TOUR_MAIN_ACTIVITY_UTILITY_HPP