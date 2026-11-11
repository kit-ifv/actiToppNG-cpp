/*
    inline constexpr std::array<float, 14 * 4> CommentedParameters = {
        0.0f, -0.2683f, -2.9111f, -5.1338f, // base,
0.0f, -0.4042f, -1.399f, -1.7418f, // employmentFulltime,
0.0f, 0.4274f, 0.3747f, -0.3285f, // employmentParttime,
0.0f, 0.1331f, -0.9105f, -2.2448f, // employmentStudent,
0.0f, 0.1219f, 1.0101f, 1.5401f, // ageIn26To35,
0.0f, 0.3386f, 1.453f, 2.1f, // ageIn36To50,
0.0f, 0.1542f, 0.9634f, 1.4808f, // ageIn51To60,
0.0f, 0.2268f, 0.7962f, 0.8747f, // ageIn61To70,
0.0f, -0.1595f, -0.5179f, -0.4314f, // areaTypeConurbation,
0.0f, -0.438f, -0.5972f, -0.4502f, // areaTypeRural,
0.0f, -0.4031f, -0.9523f, -10.7277f, // commuteOver50km,
0.0f, 0.5536f, 0.5824f, 0.6899f, // commuteIn0To5Km,
0.0f, 0.3813f, 0.9318f, 0.7007f, // householdHasChildren,
0.0f, 0.191f, 0.435f, -0.0365f, // isMale
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 25 * 4> TourAmountUtilityPackedWeights{
    0.0f, 0.0f, 0.0f, 0.0f, // 0 | BASE: BASE
    0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: EmploymentCategory::FULLTIME
    0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: EmploymentCategory::ANY_PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: EmploymentCategory::NOT_EARNING
    0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: EmploymentCategory::VOCATIONAL
    0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: EmploymentCategory::RETIRED
    0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: EmploymentCategory::STUDENT
    0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: EmploymentCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: AgeCategory::ageIn10to17
    0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: AgeCategory::ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: AgeCategory::ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: AgeCategory::ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: AgeCategory::ageIn51to60
    0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: AgeCategory::ageIn61to70
    0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: AgeCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, // 15 | AREA: AreaCategory::CONURBATION
    0.0f, 0.0f, 0.0f, 0.0f, // 16 | AREA: AreaCategory::RURAL
    0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: AreaCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, // 18 | COMMUTE_DISTANCE: CommuteDistance::UNKNOWN
    0.0f, 0.0f, 0.0f, 0.0f, // 19 | COMMUTE_DISTANCE: CommuteDistance::IN_0_TO_5KM
    0.0f, 0.0f, 0.0f, 0.0f, // 20 | COMMUTE_DISTANCE: CommuteDistance::OVER_50KM
    0.0f, 0.0f, 0.0f, 0.0f, // 21 | HASMINORS: HASMINORS == false
    0.0f, 0.0f, 0.0f, 0.0f, // 22 | HASMINORS: HASMINORS == true
    0.0f, 0.0f, 0.0f, 0.0f, // 23 | GENDER: GENDER == false
    0.0f, 0.0f, 0.0f, 0.0f, // 24 | GENDER: GENDER == true
};


inline constexpr auto TourAmountUtilitySimdWeights = fastchoice::pad_weights<8, 4>(TourAmountUtilityPackedWeights);

template<bool Padded>
struct TourAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 4;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 25;
    static constexpr std::size_t category_count = 6;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t AREA_ROWS = 3;
    static constexpr std::size_t COMMUTE_DISTANCE_OFFSET = 18;
    static constexpr std::size_t COMMUTE_DISTANCE_ROWS = 3;
    static constexpr std::size_t HASMINORS_OFFSET = 21;
    static constexpr std::size_t HASMINORS_ROWS = 2;
    static constexpr std::size_t GENDER_OFFSET = 23;
    static constexpr std::size_t GENDER_ROWS = 2;
    const float* __restrict weights =
        Padded ? TourAmountUtilitySimdWeights.data() : TourAmountUtilityPackedWeights.data();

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

        const auto areaIndex = static_cast<std::size_t>(household.area_category);
        assert(areaIndex < AREA_ROWS);
        const auto areaRow = AREA_OFFSET + areaIndex;

        const auto commute_distanceIndex = static_cast<std::size_t>(person.commute_distance_category);
        assert(commute_distanceIndex < COMMUTE_DISTANCE_ROWS);
        const auto commute_distanceRow = COMMUTE_DISTANCE_OFFSET + commute_distanceIndex;

        const auto hasminorsIndex = (household.numMinorsUpTo10 > 0);
        assert(hasminorsIndex < HASMINORS_ROWS);
        const auto hasminorsRow = HASMINORS_OFFSET + hasminorsIndex;

        const auto genderIndex = (person.gender == Gender::MALE);
        assert(genderIndex < GENDER_ROWS);
        const auto genderRow = GENDER_OFFSET + genderIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[commute_distanceRow * stride + a]
                + weights[hasminorsRow * stride + a]
                + weights[genderRow * stride + a];
        }
    }
};

using TourAmountUtility = TourAmountUtilityImpl<fastchoice::simd_padding>;
