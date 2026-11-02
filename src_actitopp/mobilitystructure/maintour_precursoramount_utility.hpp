//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_MAINTOUR_PRECURSORAMOUNT_UTILITY_HPP
#define FASTCHOICEMODEL_MAINTOUR_PRECURSORAMOUNT_UTILITY_HPP
#include <cstdio>

#include "week_routine.hpp"
inline constexpr std::array<float, 36 * 6> mainTourPrecursorAmountWeights = {
    0.0f, 0.763f, 0.4677f, -0.498f, -2.3133f, -3.3742f, // 0 base,
    0.0f, -0.176f, -0.1081f, -0.0125f, -0.1058f, 0.1436f, // 1 employment FULLTIME,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 employment ANY_PARTTIME (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 employment NOT_EARNING (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 employment VOCATIONAL (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 employment STUDENT (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER (else -> 0.0),
    0.0f, -1.6877f, -2.4572f, -2.9908f, -3.2268f, -3.4376f, // 8 mainActivity WORK,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 mainActivity LEISURE (else -> 0.0),
    0.0f, -0.9099f, -1.4774f, -1.9111f, -1.8705f, -2.5762f, // 10 mainActivity SHOPPING,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 mainActivity TRANSPORT (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 mainActivity HOME (else -> 0.0),
    0.0f, -2.5719f, -3.3469f, -4.6668f, -2.8818f, -11.8487f, // 13 mainActivity EDUCATION,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 weekday MONDAY (else -> 0.0, reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 weekday TUESDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 weekday WEDNESDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 weekday THURSDAY (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 weekday FRIDAY (else -> 0.0),
    0.0f, 0.1418f, -0.0442f, -0.2036f, -0.1871f, -0.1417f, // 19 weekday SATURDAY,
    0.0f, -0.9393f, -1.8903f, -2.555f, -3.3593f, -2.8644f, // 20 weekday SUNDAY,
    0.0f, 0.1119f, 0.2344f, 0.3343f, 0.4994f, 0.3232f, // 21 male (gender == MALE),
    0.0f, -0.938f, -1.2095f, -0.8478f, -1.6217f, -8.9737f, // 22 age 10To17,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 age 18To25 (else -> 0.0),
    0.0f, 0.0047f, 0.2807f, 0.6538f, 0.8452f, 1.7751f, // 24 age 26To35,
    0.0f, -0.0107f, 0.1175f, 0.5881f, 0.9128f, 1.4184f, // 25 age 36To50,
    0.0f, 0.0557f, 0.1013f, 0.3034f, 0.4848f, 1.3157f, // 26 age 51to60,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 age 61to70 (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 age OTHER (else -> 0.0),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 29 commute UNKNOWN (else -> 0.0),
    0.0f, 0.0946f, 0.0773f, 0.1524f, 0.5226f, 0.0508f, // 30 commute IN_0_TO_5KM,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 31 commute OVER_50KM (else -> 0.0),
    0.0f, -2.1886f, -4.7503f, -7.57f, -16.4474f, -16.1372f, // 32 averageAmountOfToursIs1,
    0.0f, -0.8743f, -1.7349f, -2.7737f, -3.4787f, -4.3569f, // 33 averageAmountOfToursIs2,
    0.0f, -0.3108f, -0.3532f, -0.4455f, -0.1075f, -0.8014f, // 34 previousDayHas0TourBeforeMainAct,
    0.0f, 0.1726f, -0.0819f, -0.2092f, -0.2115f, -0.8141f, // 35 previousDayHas1TourBeforeMainAct,
};

struct MainTourPrecursorAmountUtility {
    static constexpr std::size_t alternative_count = 6;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t MAIN_ACTIVITY_OFFSET = 8;
    static constexpr std::size_t WEEKDAY_OFFSET = 14;
    static constexpr std::size_t MALE_ROW = 21;
    static constexpr std::size_t AGE_OFFSET = 22;
    static constexpr std::size_t COMMUTE_OFFSET = 29;
    static constexpr std::size_t TOURS_IS_1_ROW = 32;
    static constexpr std::size_t TOURS_IS_2_ROW = 33;
    static constexpr std::size_t PREV_DAY_0_BEFORE_ROW = 34;
    static constexpr std::size_t PREV_DAY_1_BEFORE_ROW = 35;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine,
        const Weekday weekday,
        const ActivityType dayMainActivity,
        const bool previousDayHasNoBeforeTour,
        const bool previousDayHasOneBeforeTour
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto employment_category =
                static_cast<std::size_t>(person.employment_category);
        const auto age_category =
                static_cast<std::size_t>(person.age_category);
        const auto commute_category =
                static_cast<std::size_t>(commuteDistanceCategory(person));

        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t mainActRow = MAIN_ACTIVITY_OFFSET + static_cast<std::size_t>(dayMainActivity);
        const std::size_t weekdayRow = WEEKDAY_OFFSET + static_cast<std::size_t>(weekday);
        const std::size_t ageRow = AGE_OFFSET + age_category;
        const std::size_t commuteRow = COMMUTE_OFFSET + commute_category;

        const float isMale =
                person.gender == Gender::MALE ? 1.0f : 0.0f;
        const float toursIs1 =
                weekRoutine.averageAmountOfTours == 1 ? 1.0f : 0.0f;
        const float toursIs2 =
                weekRoutine.averageAmountOfTours == 2 ? 1.0f : 0.0f;
        const float prevDay0 =
                previousDayHasNoBeforeTour ? 1.0f : 0.0f;
        const float prevDay1 =
                previousDayHasOneBeforeTour ? 1.0f : 0.0f;

        out[0] = 0.0f; // option 0 (Kotlin: option(0) { 0.0 })
            for (std::size_t a = 1; a < N; ++a) {
                    out[a] =
                            weights[a]
                            + weights[empRow * N + a]
                            + weights[mainActRow * N + a]
                            + weights[weekdayRow * N + a]
                            + isMale * weights[MALE_ROW * N + a]
                            + weights[ageRow * N + a]
                            + weights[commuteRow * N + a]
                            + toursIs1 * weights[TOURS_IS_1_ROW * N + a]
                            + toursIs2 * weights[TOURS_IS_2_ROW * N + a]
                            + prevDay0 * weights[PREV_DAY_0_BEFORE_ROW * N + a]
                            + prevDay1 * weights[PREV_DAY_1_BEFORE_ROW * N + a]
                    ;
            }
    }
};
#endif //FASTCHOICEMODEL_MAINTOUR_PRECURSORAMOUNT_UTILITY_HPP