//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_IMMOBILE_DAYS_UTILITY_HPP
#define FASTCHOICEMODEL_IMMOBILE_DAYS_UTILITY_HPP
#include "week_routine.hpp"

inline constexpr std::array<float, 24 * 8> homeDayWeights = {
    0.0f, 3.5739f, 7.632f, 11.8825f, 15.1575f, 18.9161f, 22.0357f, 21.1712f, // 0 base,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 employment FULLTIME,
    0.0f, -0.3249f, -0.7489f, -1.1891f, -1.5659f, -1.4267f, -2.4041f, -8.8502f, // 2 employment NOT_EARNING,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 employment VOCATIONAL,
    0.0f, -0.3439f, -0.6659f, -1.1118f, -1.4033f, -1.5383f, -2.0068f, -14.6527f, // 4 employment RETIRED,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment STUDENT,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 employment OTHER, (row 7, ANY_PARTTIME, follows below)
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment ANY_PARTTIME,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 age 10To17,
    0.0f, 0.3145f, 0.3366f, 0.8478f, 0.8321f, 1.5662f, 0.6195f, -9.3926f, // 9 age 18To25,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 age 26To35,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 age 36To50,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 age 51to60,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 age 61to70,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 age OTHER,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 area CONURBATION,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 area RURAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 area OTHER,
    0.0f, -0.1346f, -0.2981f, -0.5397f, -0.4287f, -0.7466f, -1.0575f, -0.4333f, // 18 amountOfYouths (numMinorsBelow18),
    0.0f, -0.276f, -0.409f, -0.2338f, -0.1296f, -0.1758f, -0.2178f, 12.4611f, // 19 isMale (gender == MALE),
    0.0f, -0.3952f, -1.075f, -2.0793f, -2.9798f, -4.6381f, -5.9946f, -12.3041f, // 20 amountOfWorkingDays,
    0.0f, -0.2284f, -0.7947f, -1.8776f, -2.643f, -4.1567f, -6.0716f, -13.9196f, // 21 amountOfEducationDays,
    0.0f, -0.5973f, -1.197f, -1.9709f, -2.791f, -4.1593f, -5.9283f, -25.179f, // 22 amountOfLeisureDays,
    0.0f, -0.3244f, -0.9637f, -1.8096f, -2.8184f, -4.4475f, -6.6534f, -25.2436f, // 23 amountOfShoppingDays
};

struct HomeDaysUtility {
    static constexpr std::size_t alternative_count = 8;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t YOUTHS_ROW = 18;
    static constexpr std::size_t MALE_ROW = 19;
    static constexpr std::size_t WORKDAY_ROW = 20;
    static constexpr std::size_t EDUCATIONDAY_ROW = 21;
    static constexpr std::size_t LEISUREDAY_ROW = 22;
    static constexpr std::size_t SHOPPINGDAY_ROW = 23;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto employment_category =
                static_cast<std::size_t>(person.employment_category);
        const auto age_category =
                static_cast<std::size_t>(person.age_category);

        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t ageRow = AGE_OFFSET + age_category;
        // Area block is unused in this model (no area parameters in Kotlin),
        // but the row grid is kept identical to the other day-choice models.

        const float amountYouths =
                static_cast<float>(household.numMinorsBelow18);
        const float isMale =
                person.gender == Gender::MALE ? 1.0f : 0.0f;

        const int amount_workdays = weekRoutine.amountOfWorkingDays;
        const int amount_educationdays = weekRoutine.amountOfEducationDays;
        const int amount_leisuredays = weekRoutine.amountOfLeisureDays;
        const int amount_shoppingdays = weekRoutine.amountOfShoppingDays;

        for (std::size_t a = 0; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[ageRow * N + a]
                    + amountYouths * weights[YOUTHS_ROW * N + a]
                    + isMale * weights[MALE_ROW * N + a]
                    + amount_workdays * weights[WORKDAY_ROW * N + a]
                    + amount_educationdays * weights[EDUCATIONDAY_ROW * N + a]
                    + amount_leisuredays * weights[LEISUREDAY_ROW * N + a]
                    + amount_shoppingdays * weights[SHOPPINGDAY_ROW * N + a]
            ;
        }
    }
};

#endif //FASTCHOICEMODEL_IMMOBILE_DAYS_UTILITY_HPP