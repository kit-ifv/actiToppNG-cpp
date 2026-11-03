//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_SIDE_TOUR_PRECURSOR_UTILITY_HPP
#define FASTCHOICEMODEL_SIDE_TOUR_PRECURSOR_UTILITY_HPP

#include <array>
#include <algorithm>

#include "week_routine.hpp"
#include "person.hpp"

// Tour-level attributes needed by the side-tour precursor model.
// NOTE: placeholder definition — crosscheck the real struct later.
struct TourAlternative {
    bool isBeforeMainTour = false;
    bool isAfterMainTour = false;
    ActivityType mainActivityType = ActivityType::HOME;
    Weekday dayOfWeek = Weekday::MONDAY;
};

inline constexpr std::array<float, 30 * 6> sideTourPrecursorWeights = {
    0.0f, -1.5334f, -2.6983f, -3.3992f, -4.5555f, -4.4273f, // 0 base,
    0.0f, -0.5963f, -0.9454f, -0.9943f, -1.6154f, -1.8531f, // 1 tourIsBeforeMainTour,
    0.0f, -0.7165f, -1.0733f, -1.5503f, -1.812f, -1.8879f, // 2 tourIsAfterMainTour,
    0.0f, -0.3789f, -0.1161f, -0.7125f, -0.283f, -0.9325f, // 3 tourMainActivityType WORK,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 tourMainActivityType LEISURE (reference),
    0.0f, 0.1317f, 0.0488f, -0.1926f, 0.0747f, -0.7311f, // 5 tourMainActivityType SHOPPING,
    0.0f, -0.4666f, -0.258f, -0.5158f, -0.1849f, -0.41f, // 6 tourMainActivityType TRANSPORT,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 tourMainActivityType HOME (reference),
    0.0f, -1.4326f, -1.1785f, -1.9518f, -1.5008f, -2.6543f, // 8 tourMainActivityType EDUCATION,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 weekday MONDAY (reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 weekday TUESDAY,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 weekday WEDNESDAY,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 weekday THURSDAY,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 weekday FRIDAY,
    0.0f, -0.172f, -0.2537f, -0.3903f, -0.2954f, -0.5969f, // 14 weekday SATURDAY (tag_sa),
    0.0f, -0.5308f, -1.0807f, -1.3523f, -1.0478f, -2.2775f, // 15 weekday SUNDAY (tag_so),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 age 10To17 (reference),
    0.0f, 0.3741f, 0.3858f, 0.3273f, 0.1626f, 0.4454f, // 17 age 18To25 (alter_18bis35),
    0.0f, 0.3741f, 0.3858f, 0.3273f, 0.1626f, 0.4454f, // 18 age 26To35 (alter_18bis35),
    0.0f, 0.229f, 0.1643f, 0.0822f, 0.0455f, 0.08f, // 19 age 36To50 (alter_36bis50),
    0.0f, 0.0832f, 0.1188f, 0.0762f, 0.0991f, 0.4022f, // 20 age 51To60 (alter_51bis60),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 age 61To70 (reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 age OTHER (reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 amountOfTours == 0 (reference),
    0.0f, 1.0682f, 1.763f, 2.2201f, 2.4098f, 3.1419f, // 24 amountOfTours == 1 (taghat1tour),
    0.0f, 0.5393f, 0.8818f, 1.028f, 1.2911f, 1.5784f, // 25 amountOfTours == 2 (taghat2touren),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 averageAmountOfActivities == 0 (reference),
    0.0f, -3.1187f, -4.9836f, -16.8269f, -17.0225f, -17.3409f, // 27 averageAmountOfActivities == 1 (mean_1akt),
    0.0f, -1.4959f, -2.3602f, -3.5207f, -4.046f, -5.4947f, // 28 averageAmountOfActivities == 2 (mean_2akt),
    0.0f, -0.5852f, -0.911f, -1.3387f, -1.6038f, -2.6838f, // 29 averageAmountOfActivities == 3 (mean_3akt),
};

struct SideTourPrecursorUtility {
    static constexpr std::size_t alternative_count = 6;

    static constexpr std::size_t BEFORE_MAIN_TOUR_ROW = 1;
    static constexpr std::size_t AFTER_MAIN_TOUR_ROW = 2;
    static constexpr std::size_t TOUR_MAIN_ACTIVITY_OFFSET = 3;
    static constexpr std::size_t WEEKDAY_OFFSET = 9;
    static constexpr std::size_t AGE_OFFSET = 16;
    static constexpr std::size_t TOURS_OFFSET = 23;
    static constexpr std::size_t ACTIVITIES_OFFSET = 26;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine,
        const TourAlternative &tour
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto main_activity =
                static_cast<std::size_t>(tour.mainActivityType);
        const auto weekday =
                static_cast<std::size_t>(tour.dayOfWeek);
        const auto age_category =
                static_cast<std::size_t>(person.age_category);

        const std::size_t tourMainActivityRow = TOUR_MAIN_ACTIVITY_OFFSET + main_activity;
        const std::size_t weekdayRow = WEEKDAY_OFFSET + weekday;
        const std::size_t ageRow = AGE_OFFSET + age_category;

        // Categorical counts: 0 -> reference row, values above the highest
        // parameterised category fall back to the last parameterised row
        // (matches Kotlin `else -> 0.0` semantics for >= 1 / >= 2 / >= 4).
        const int amountOfTours = std::max(weekRoutine.averageAmountOfTours, 0);
        const std::size_t toursRow = TOURS_OFFSET +
                std::min<std::size_t>(static_cast<std::size_t>(amountOfTours), 2);

        const int averageActivities = std::max(weekRoutine.averageAmountOfActivities, 0);
        const std::size_t activitiesRow = ACTIVITIES_OFFSET +
                std::min<std::size_t>(static_cast<std::size_t>(averageActivities), 3);

        for (std::size_t a = 0; a < N; ++a) {
            out[a] =
                    weights[a]
                    + (tour.isBeforeMainTour ? 1.0f : 0.0f) * weights[BEFORE_MAIN_TOUR_ROW * N + a]
                    + (tour.isAfterMainTour ? 1.0f : 0.0f) * weights[AFTER_MAIN_TOUR_ROW * N + a]
                    + weights[tourMainActivityRow * N + a]
                    + weights[weekdayRow * N + a]
                    + weights[ageRow * N + a]
                    + weights[toursRow * N + a]
                    + weights[activitiesRow * N + a]
            ;
        }
    }
};
#endif //FASTCHOICEMODEL_SIDE_TOUR_PRECURSOR_UTILITY_HPP