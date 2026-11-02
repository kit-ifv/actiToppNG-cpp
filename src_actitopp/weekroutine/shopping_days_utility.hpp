//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_SHOPPING_DAYS_UTILITY_HPP
#define FASTCHOICEMODEL_SHOPPING_DAYS_UTILITY_HPP
#include <array>

#include "week_routine.hpp"

inline constexpr std::array<float, 21 * 8> leisureDayWeights = {
    0.0f, 0.9053f, 1.6032f, 1.8425f, 1.8553f, 1.662f, 0.9768f, -0.5037f, // base,
    0.0f, 0.0556f, 0.0908f, -0.0876f, -0.2713f, -0.3127f, -0.4578f, -0.2544f, // employmentIsEarning, FULLTIME
    0.0f, 0.0556f, 0.0908f, -0.0876f, -0.2713f, -0.3127f, -0.4578f, -0.2544f, // employmentIsEarning, PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // NOTEARNING
    0.0f, -0.1432f, -0.7189f, -0.9395f, -1.0351f, -1.2987f, -2.738f, -0.9605f, // employmentVocational,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // Retired
    0.0f, -0.0939f, -0.4189f, -0.8263f, -1.0863f, -1.2827f, -1.5374f, -1.0175f, // emplomentStudent,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // Other
    0.0f, -0.2341f, -0.7975f, -1.3385f, -1.6907f, -3.1522f, -3.3079f, -11.3719f, // ageIn10To17,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // ageIn51to60
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // ageIn61to70
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // OTHER
    0.0f, -0.3859f, -0.3414f, -0.4664f, -0.6626f, -0.648f, -0.8533f, -0.8707f, // areaTypeIsRural,
    0.0f, 0.1679f, 0.1636f, 0.2795f, 0.3847f, 0.4411f, 0.4446f, 0.6513f, // areaTypeIsConurbation,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, .0f, // OTHER
    0.0f, -0.0943f, -0.2019f, -0.2749f, -0.3279f, -0.3836f, -0.435f, -0.4274f, // amountOfWorkingDays,
    0.0f, -0.2162f, -0.3122f, -0.4017f, -0.5432f, -0.5795f, -0.5509f, -0.5946f, // amountOfEducationDays,
    0.0f, 0.0807f, 0.095f, 0.1456f, 0.1704f, 0.1608f, 0.1825f, 0.1052f, // amountOfLeisureDays
};

struct ShoppingDaysUtility {
    static constexpr std::size_t alternative_count = 8;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t WORKDAY_OFFSET = 18;
    static constexpr std::size_t EDUCATIONDAY_OFFSET = 19;
    static constexpr std::size_t LEISUREDAY_OFFSET = 20;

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
        const auto area_category =
                static_cast<std::size_t>(household.area_category);


        const int amount_workdays = (weekRoutine.amountOfWorkingDays);
        const int amount_educationdays = (weekRoutine.amountOfEducationDays);
        const int amount_leisuredays = (weekRoutine.amountOfLeisureDays);

        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t ageRow = AGE_OFFSET + age_category;
        const std::size_t areaRow = AREA_OFFSET + area_category;
        constexpr std::size_t workingDayRow = WORKDAY_OFFSET;
        constexpr std::size_t educationDayRow = EDUCATIONDAY_OFFSET;
        constexpr std::size_t leisureDayRow = LEISUREDAY_OFFSET;

        for (std::size_t a = 0; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[ageRow * N + a]
                    + weights[areaRow * N + a]
                    + amount_workdays * weights[workingDayRow * N + a]
                    + amount_educationdays * weights[educationDayRow * N + a]
                    + amount_leisuredays * weights[leisureDayRow * N + a]
            ;
        }
    }
};
#endif //FASTCHOICEMODEL_SHOPPING_DAYS_UTILITY_HPP
