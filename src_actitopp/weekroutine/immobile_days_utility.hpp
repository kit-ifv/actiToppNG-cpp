/*
    inline constexpr std::array<float, 10 * 8> CommentedParameters = {
        0.0f, 3.5739f, 7.632f, 11.8825f, 15.1575f, 18.9161f, 22.0357f, 21.1712f, // base,
0.0f, -0.3249f, -0.7489f, -1.1891f, -1.5659f, -1.4267f, -2.4041f, -8.8502f, // employmentNotEarning,
0.0f, -0.3439f, -0.6659f, -1.1118f, -1.4033f, -1.5383f, -2.0068f, -14.6527f, // employmentRetired,
0.0f, 0.3145f, 0.3366f, 0.8478f, 0.8321f, 1.5662f, 0.6195f, -9.3926f, // ageIn18To25,
0.0f, -0.1346f, -0.2981f, -0.5397f, -0.4287f, -0.7466f, -1.0575f, -0.4333f, // amountOfYouths,
0.0f, -0.276f, -0.409f, -0.2338f, -0.1296f, -0.1758f, -0.2178f, 12.4611f, // isMale,
0.0f, -0.3952f, -1.075f, -2.0793f, -2.9798f, -4.6381f, -5.9946f, -12.3041f, // amountOfWorkingDays,
0.0f, -0.2284f, -0.7947f, -1.8776f, -2.643f, -4.1567f, -6.0716f, -13.9196f, // amountOfEducationDays,
0.0f, -0.5973f, -1.197f, -1.9709f, -2.791f, -4.1593f, -5.9283f, -25.179f, // amountOfLeisureDays,
0.0f, -0.3244f, -0.9637f, -1.8096f, -2.8184f, -4.4475f, -6.6534f, -25.2436f, // amountOfShoppingDays
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 22 * 8> ImmobileDaysUtilityPackedWeights{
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
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AMOUNT_YOUTHS: AMOUNT_YOUTHS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | GENDER: GENDER == false
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | GENDER: GENDER == true
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | AMOUNT_WORKDAYS: AMOUNT_WORKDAYS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | AMOUNT_EDUCATIONDAYS: AMOUNT_EDUCATIONDAYS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | AMOUNT_LEISUREDAYS: AMOUNT_LEISUREDAYS
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | AMOUNT_SHOPPINGDAYS: AMOUNT_SHOPPINGDAYS
};


inline constexpr auto ImmobileDaysUtilitySimdWeights = fastchoice::pad_weights<8, 8>(ImmobileDaysUtilityPackedWeights);

template<bool Padded>
struct ImmobileDaysUtilityImpl {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 22;
    static constexpr std::size_t category_count = 3;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AMOUNT_YOUTHS_OFFSET = 15;
    static constexpr std::size_t AMOUNT_YOUTHS_ROWS = 1;
    static constexpr std::size_t GENDER_OFFSET = 16;
    static constexpr std::size_t GENDER_ROWS = 2;
    static constexpr std::size_t AMOUNT_WORKDAYS_OFFSET = 18;
    static constexpr std::size_t AMOUNT_WORKDAYS_ROWS = 1;
    static constexpr std::size_t AMOUNT_EDUCATIONDAYS_OFFSET = 19;
    static constexpr std::size_t AMOUNT_EDUCATIONDAYS_ROWS = 1;
    static constexpr std::size_t AMOUNT_LEISUREDAYS_OFFSET = 20;
    static constexpr std::size_t AMOUNT_LEISUREDAYS_ROWS = 1;
    static constexpr std::size_t AMOUNT_SHOPPINGDAYS_OFFSET = 21;
    static constexpr std::size_t AMOUNT_SHOPPINGDAYS_ROWS = 1;
    const float* __restrict weights =
        Padded ? ImmobileDaysUtilitySimdWeights.data() : ImmobileDaysUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household,
        const WeekRoutine &weekRoutine
    ) const {
        const auto employmentIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentIndex;

        const auto ageIndex = static_cast<std::size_t>(person.age_category);
        assert(ageIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageIndex;

        const auto amount_youthsValue = (household.numMinorsBelow18);

        const auto genderIndex = (person.gender == Gender::MALE);
        assert(genderIndex < GENDER_ROWS);
        const auto genderRow = GENDER_OFFSET + genderIndex;

        const auto amount_workdaysValue = (static_cast<float>(weekRoutine.amountOfWorkingDays));

        const auto amount_educationdaysValue = (static_cast<float>(weekRoutine.amountOfEducationDays));

        const auto amount_leisuredaysValue = (static_cast<float>(weekRoutine.amountOfLeisureDays));

        const auto amount_shoppingdaysValue = (static_cast<float>(weekRoutine.amountOfShoppingDays));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + amount_youthsValue * weights[AMOUNT_YOUTHS_OFFSET * stride + a]
                + weights[genderRow * stride + a]
                + amount_workdaysValue * weights[AMOUNT_WORKDAYS_OFFSET * stride + a]
                + amount_educationdaysValue * weights[AMOUNT_EDUCATIONDAYS_OFFSET * stride + a]
                + amount_leisuredaysValue * weights[AMOUNT_LEISUREDAYS_OFFSET * stride + a]
                + amount_shoppingdaysValue * weights[AMOUNT_SHOPPINGDAYS_OFFSET * stride + a];
        }
    }
};

using ImmobileDaysUtility = ImmobileDaysUtilityImpl<fastchoice::simd_padding>;
