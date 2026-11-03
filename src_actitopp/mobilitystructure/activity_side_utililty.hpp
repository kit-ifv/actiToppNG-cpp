//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_SIDE_ACTIVITY_TYPE_UTILITY_HPP
#define FASTCHOICEMODEL_SIDE_ACTIVITY_TYPE_UTILITY_HPP

#include <array>
#include <algorithm>

#include "activity_type.hpp"
#include "weekday.hpp"
#include "week_routine.hpp"

enum class Position : std::uint8_t {
    BEFORE = 0,
    AFTER = 1,
    OTHER = 2,
};

// Alternative-level attributes for the side-activity-type model.
// NOTE: placeholder definition — crosscheck the real struct later.
struct ActivityAlternative {
    Position tourPositionToMain = Position::OTHER;      // tourliegtvor-/nachhaupttour
    Position positionToMainActivity = Position::OTHER;  // aktliegtvorhauptakt
    ActivityType tourMainActivity = ActivityType::HOME;     // tourtyp_*
    ActivityType dayMainActivity = ActivityType::HOME;      // haupttour_*
    Weekday dayOfWeek = Weekday::MONDAY;                    // tag_*
    int numTourActivities = 0;                              // tourhat2/3/4akt
};

// Columns follow ActivityType enum order:
// WORK(0), LEISURE(1, zero reference), SHOPPING(2), TRANSPORT(3), EDUCATION(4).
// The Kotlin source order was WORK, EDUCATION, SHOPPING, TRANSPORT — permuted here.
inline constexpr std::array<float, 41 * 6> sideActivityTypeWeights = {
    0.0f, -1.2102f, 0.0f, -0.5102f, -1.6982f, -0.2896f, // 0 base,
    0.0f, -0.1735f, 0.0f, 0.3259f, 0.2652f, 0.4685f, // 1 tourPositionToMain == BEFORE (tourliegtvorhaupttour),
    0.0f, -1.2508f, 0.0f, 0.3171f, -0.0328f, -0.1368f, // 2 tourPositionToMain == AFTER (tourliegtnachhaupttour),
    0.0f, 0.9232f, 0.0f, 0.5881f, 0.8281f, -0.1613f, // 3 positionToMainActivity == BEFORE (aktliegtvorhauptakt),
    0.0f, 1.1085f, 0.0f, 1.0137f, 2.916f, 0.9678f, // 4 tourMainActivity WORK (tourtyp_work),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 tourMainActivity LEISURE (reference),
    0.0f, 0.8789f, 0.0f, 1.1928f, 1.0241f, 1.7814f, // 6 tourMainActivity SHOPPING (tourtyp_shopping),
    0.0f, -0.1551f, 0.0f, 1.3146f, 0.8938f, 1.1717f, // 7 tourMainActivity TRANSPORT (tourtyp_transport),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 tourMainActivity HOME (reference),
    0.0f, 1.312f, 0.0f, 0.5672f, 1.4195f, 0.6501f, // 9 tourMainActivity EDUCATION (tourtyp_education),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 weekday MONDAY (reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 weekday TUESDAY,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 weekday WEDNESDAY,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 weekday THURSDAY,
    0.0f, -0.5384f, 0.0f, -0.0264f, -0.2467f, -0.00215f, // 14 weekday FRIDAY (tag_fr),
    0.0f, -3.0813f, 0.0f, -0.6922f, -1.4383f, -0.374f, // 15 weekday SATURDAY (tag_sa),
    0.0f, -2.7102f, 0.0f, -0.9313f, -1.7615f, -2.0753f, // 16 weekday SUNDAY (tag_so),
    0.0f, -0.1757f, 0.0f, 0.0241f, -0.5643f, -0.0343f, // 17 dayMainActivity WORK (haupttour_work),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 dayMainActivity LEISURE (reference),
    0.0f, -0.2551f, 0.0f, -0.0995f, 0.2582f, -0.1403f, // 19 dayMainActivity SHOPPING (haupttour_shopping),
    0.0f, -0.3626f, 0.0f, -0.0195f, 0.2261f, -0.2957f, // 20 dayMainActivity TRANSPORT (haupttour_transport),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 dayMainActivity HOME (reference),
    0.0f, -0.8118f, 0.0f, -0.2241f, -0.2211f, -0.1284f, // 22 dayMainActivity EDUCATION (haupttour_education),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 numTourActivities == 0 (reference),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 24 numTourActivities == 1 (reference),
    0.0f, -0.0548f, 0.0f, 0.3532f, -1.1914f, 0.4346f, // 25 numTourActivities == 2 (tourhat2akt),
    0.0f, 0.4142f, 0.0f, 0.4179f, -0.3814f, 0.1806f, // 26 numTourActivities == 3 (tourhat3akt),
    0.0f, 0.0536f, 0.0f, 0.1415f, -0.426f, 0.1775f, // 27 numTourActivities == 4 (tourhat4akt),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 numTourActivities else (reference),
    0.0f, -0.1357f, 0.0f, -0.0887f, -16.2867f, -0.0357f, // 29 amountOfWorkingDays == 0 (anzahl_arbeitstage0),
    0.0f, -0.1555f, 0.0f, -0.1132f, -0.7809f, -0.0262f, // 30 amountOfWorkingDays == 1 (anzahl_arbeitstage1),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 31 amountOfWorkingDays else (reference),
    0.0f, -20.7038f, 0.0f, 0.0895f, 0.205f, 0.1476f, // 32 amountOfEducationDays == 0 (anzahl_bildungstage0),
    0.0f, -1.3224f, 0.0f, -0.1142f, 0.505f, 0.1196f, // 33 amountOfEducationDays == 1 (anzahl_bildungstage1),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 34 amountOfEducationDays else (reference),
    0.0f, -0.1372f, 0.0f, 0.2009f, 0.5511f, -16.8443f, // 35 amountOfShoppingDays == 0 (anzahl_shoppingtage0),
    0.0f, -0.0549f, 0.0f, 0.1095f, 0.4023f, -1.2287f, // 36 amountOfShoppingDays == 1 (anzahl_shoppingtage1),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 37 amountOfShoppingDays else (reference),
    0.0f, 0.2432f, 0.0f, -17.9573f, 0.2282f, -0.1487f, // 38 amountOfServiceDays == 0 (anzahl_transporttage0),
    0.0f, 0.3539f, 0.0f, -1.3423f, 0.1984f, -0.0937f, // 39 amountOfServiceDays == 1 (anzahl_transporttage1),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 40 amountOfServiceDays else (reference),
};

struct SideActivityTypeUtility {
    static constexpr std::size_t alternative_count = 5; // WORK, LEISURE, SHOPPING, TRANSPORT, EDUCATION

    static constexpr std::size_t TOUR_POSITION_BEFORE_ROW = 1;
    static constexpr std::size_t TOUR_POSITION_AFTER_ROW = 2;
    static constexpr std::size_t ACTIVITY_BEFORE_MAIN_ROW = 3;
    static constexpr std::size_t TOUR_MAIN_ACTIVITY_OFFSET = 4;
    static constexpr std::size_t WEEKDAY_OFFSET = 10;
    static constexpr std::size_t DAY_MAIN_ACTIVITY_OFFSET = 17;
    static constexpr std::size_t NUM_TOUR_ACTIVITIES_OFFSET = 23;
    static constexpr std::size_t WORKING_DAYS_OFFSET = 29;
    static constexpr std::size_t EDUCATION_DAYS_OFFSET = 32;
    static constexpr std::size_t SHOPPING_DAYS_OFFSET = 35;
    static constexpr std::size_t SERVICE_DAYS_OFFSET = 38;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const WeekRoutine &weekRoutine,
        const ActivityAlternative &alt
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto tour_main_activity =
                static_cast<std::size_t>(alt.tourMainActivity);
        const auto day_main_activity =
                static_cast<std::size_t>(alt.dayMainActivity);
        const auto weekday =
                static_cast<std::size_t>(alt.dayOfWeek);

        const std::size_t tourMainActivityRow = TOUR_MAIN_ACTIVITY_OFFSET + tour_main_activity;
        const std::size_t dayMainActivityRow = DAY_MAIN_ACTIVITY_OFFSET + day_main_activity;
        const std::size_t weekdayRow = WEEKDAY_OFFSET + weekday;

        // numTourActivities: 0/1 and >= 5 are the zero reference rows
        // (matches Kotlin `else -> 0.0`); 2..4 are parameterised.
        const int numTourActivities = std::max(alt.numTourActivities, 0);
        const std::size_t numTourActivitiesRow = NUM_TOUR_ACTIVITIES_OFFSET +
                std::min<std::size_t>(static_cast<std::size_t>(numTourActivities), 5);

        // Day counts: value 0 and value 1 are parameterised, anything else
        // (including >= 2) falls back to the zero reference row.
        const auto dayCountRow = [](std::size_t offset, int value) -> std::size_t {
            return offset + std::min<std::size_t>(
                    static_cast<std::size_t>(std::max(value, 0)), 2);
        };
        const std::size_t workingDaysRow =
                dayCountRow(WORKING_DAYS_OFFSET, weekRoutine.amountOfWorkingDays);
        const std::size_t educationDaysRow =
                dayCountRow(EDUCATION_DAYS_OFFSET, weekRoutine.amountOfEducationDays);
        const std::size_t shoppingDaysRow =
                dayCountRow(SHOPPING_DAYS_OFFSET, weekRoutine.amountOfShoppingDays);
        const std::size_t serviceDaysRow =
                dayCountRow(SERVICE_DAYS_OFFSET, weekRoutine.amountOfServiceDays);

        for (std::size_t a = 0; a < N; ++a) {
            float u = weights[a]
                    + weights[tourMainActivityRow * N + a]
                    + weights[weekdayRow * N + a]
                    + weights[dayMainActivityRow * N + a]
                    + weights[numTourActivitiesRow * N + a]
                    + weights[workingDaysRow * N + a]
                    + weights[educationDaysRow * N + a]
                    + weights[shoppingDaysRow * N + a]
                    + weights[serviceDaysRow * N + a]
            ;

            // Position dummies (not enum-jumpable blocks, see rows 1-3).
            if (alt.tourPositionToMain == Position::BEFORE) {
                u += weights[TOUR_POSITION_BEFORE_ROW * N + a];
            } else if (alt.tourPositionToMain == Position::AFTER) {
                u += weights[TOUR_POSITION_AFTER_ROW * N + a];
            }
            if (alt.positionToMainActivity == Position::BEFORE) {
                u += weights[ACTIVITY_BEFORE_MAIN_ROW * N + a];
            }

            out[a] = u;
        }
        // LEISURE keeps its constant utility 0.0 via its all-zero column.
    }
};
#endif //FASTCHOICEMODEL_SIDE_ACTIVITY_TYPE_UTILITY_HPP