//
// Created by fi7528 on 31.10.2026.
//

#ifndef FASTCHOICEMODEL_EDUCATION_DAYS_UTILITY_HPP
#define FASTCHOICEMODEL_EDUCATION_DAYS_UTILITY_HPP
#include <array>
inline constexpr std::array educationDayWeights = {
    0.0f, -3.6837f, -5.3808f, -7.2629f, -7.6147f, -6.2095f, -19.9765f, -8.6375f, // 0 base,
    0.0f, -0.0309f, 0.6181f, 0.6163f, 0.1156f, 0.7225f, 6.9806f, -8.461f, // 1 employmentIsEarning, Fulltime
    0.0f, -0.0309f, 0.6181f, 0.6163f, 0.1156f, 0.7225f, 6.9806f, -8.461f, // employmentIsEarning, PARttime
    .0f, .0f, .0f, .0f, .0f, .0f, .0f, .0f, // Not Earning
    0.0f, 1.9284f, 3.3246f, 2.9263f, 3.1657f, 4.3272f, 10.7913f, 4.4255f, // employmentVocational,
    .0f, .0f, .0f, .0f, .0f, .0f, .0f, .0f, // Retired
    0.0f, 1.7797f, 3.0265f, 3.1352f, 3.3109f, 3.9314f, 10.1357f, 3.0937f, // emplomentStudent,
    .0f, .0f, .0f, .0f, .0f, .0f, .0f, .0f, // EmploymentCategory::OTHER
    0.0f, 1.1245f, 2.3716f, 5.0566f, 6.5826f, 6.3976f, 10.1219f, 3.2337f, // 8 ageIn10to17,
    0.0f, 1.0811f, 1.6515f, 3.8711f, 4.5985f, 3.741f, 8.2822f, 2.3171f, // ageIn18To25,
    0.0f, 0.236f, 0.7754f, 2.8639f, 3.6671f, 2.1711f, 6.8287f, -4.1795f, // ageIn26To35,
    0.0f, 0.1252f, 0.404f, 1.8879f, 2.5828f, 2.0582f, 6.3302f, -3.5479f, // ageIn36To50,
    .0f, .0f, .0f, .0f, .0f, .0f, .0f, .0f, //     ageIn51to60,
    .0f, .0f, .0f, .0f, .0f, .0f, .0f, .0f, //     ageIn61to70,
    .0f, .0f, .0f, .0f, .0f, .0f, .0f, .0f, //     OTHER
    0.0f, -0.0419f, -0.1913f, -0.3825f, -0.6194f, -0.9444f, -0.8178f, -0.8655f, //15 amountOfWorkingDays
};


#include "../week_routine.hpp"

struct EducationDaysUtility {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t WORKDAY_OFFSET = 15;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        const std::size_t from,
        const std::size_t to,
        float *__restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto employment_category = static_cast<std::size_t>(person.employment_category);
        const auto age_category = static_cast<std::size_t>(person.age_category);
        const auto amount_workdays = weekRoutine.amountOfWorkingDays;
        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t ageRow = AGE_OFFSET + age_category;
        constexpr std::size_t workingDayRow = WORKDAY_OFFSET;



        for (std::size_t a = 0; a < 8; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[ageRow * N + a]
                    + amount_workdays * weights[workingDayRow * N + a];
        }
    }
};
#endif //FASTCHOICEMODEL_EDUCATION_DAYS_UTILITY_HPP
