/*
    inline constexpr std::array<float, 9 * 8> CommentedParameters = {
        0.0f, -3.6837f, -5.3808f, -7.2629f, -7.6147f, -6.2095f, -19.9765f, -8.6375f, // base,
0.0f, -0.0309f, 0.6181f, 0.6163f, 0.1156f, 0.7225f, 6.9806f, -8.461f, // employmentIsEarning,
0.0f, 1.7797f, 3.0265f, 3.1352f, 3.3109f, 3.9314f, 10.1357f, 3.0937f, // emplomentStudent,
0.0f, 1.9284f, 3.3246f, 2.9263f, 3.1657f, 4.3272f, 10.7913f, 4.4255f, // employmentVocational,
0.0f, 1.1245f, 2.3716f, 5.0566f, 6.5826f, 6.3976f, 10.1219f, 3.2337f, // ageIn10to17,
0.0f, 1.0811f, 1.6515f, 3.8711f, 4.5985f, 3.741f, 8.2822f, 2.3171f, // ageIn18To25,
0.0f, 0.236f, 0.7754f, 2.8639f, 3.6671f, 2.1711f, 6.8287f, -4.1795f, // ageIn26To35,
0.0f, 0.1252f, 0.404f, 1.8879f, 2.5828f, 2.0582f, 6.3302f, -3.5479f, // ageIn36To50,
0.0f, -0.0419f, -0.1913f, -0.3825f, -0.6194f, -0.9444f, -0.8178f, -0.8655f, // amountOfWorkingDays
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 16 * 8> EducationDaysUtilityPackedWeights{
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 0 | BASE: BASE
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: EmploymentCategory::FULLTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: EmploymentCategory::ANY_PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: EmploymentCategory::NOT_EARNING
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: EmploymentCategory::VOCATIONAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: EmploymentCategory::RETIRED
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: EmploymentCategory::STUDENT
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: EmploymentCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: AgeCategory::ageIn10to17
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: AgeCategory::ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: AgeCategory::ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: AgeCategory::ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: AgeCategory::ageIn51to60
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: AgeCategory::ageIn61to70
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: AgeCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AMOUNT_WORKDAYS: AMOUNT_WORKDAYS
};


inline constexpr auto EducationDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(EducationDaysUtilityPackedWeights);

template<bool Padded>
struct EducationDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 16;
    static constexpr std::size_t category_count = 2;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AMOUNT_WORKDAYS_OFFSET = 15;
    static constexpr std::size_t AMOUNT_WORKDAYS_ROWS = 1;
    const float* __restrict weights =
        Padded ? EducationDaysUtilitySimdWeights.data() : EducationDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const WeekRoutine &weekRoutine
    ) const {
        const auto employmentIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentIndex;

        const auto ageIndex = static_cast<std::size_t>(person.age_category);
        assert(ageIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageIndex;

        const auto amount_workdaysValue = (static_cast<float>(weekRoutine.amountOfWorkingDays));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + amount_workdaysValue * weights[AMOUNT_WORKDAYS_OFFSET * stride + a];
        }
    }
};

using EducationDaysUtility = EducationDaysUtilityImpl<fastchoice::simd_padding>;
