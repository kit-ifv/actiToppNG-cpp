/*
    inline constexpr std::array<float, 12 * 6> CommentedParameters = {
        0.0f, 0.3956f, -0.9043f, -2.5651f, -3.7358f, -4.6359f, // base,
0.0f, 0.4052f, 0.679f, 0.8759f, 0.9369f, 0.9776f, // beruf_teilzeit,
0.0f, 0.3082f, 0.2746f, 0.2732f, 0.3443f, 0.5584f, // beruf_schueler,
0.0f, 0.2121f, 0.1893f, 0.9468f, 0.5735f, 0.3049f, // beruf_azubi,
0.0f, 0.4286f, 1.1473f, 1.6813f, 1.8968f, 2.0686f, // alter_26bis35,
0.0f, 0.535f, 1.1567f, 1.7647f, 1.7846f, 1.8213f, // alter_36bis50,
0.0f, 0.3188f, 0.6968f, 1.1197f, 1.0495f, 1.4204f, // alter_51bis60,
0.0f, 0.3318f, 0.6427f, 0.8423f, 0.5129f, 0.4929f, // alter_61bis70,
0.0f, -0.5865f, -0.6093f, -1.005f, -0.3769f, -0.0415f, // Raumtyp_mobitopp_rural,
0.0f, -0.1666f, -0.4316f, -0.4089f, -0.3099f, -0.1946f, // pendeln_ueber50km,
0.0f, 0.2628f, 0.3914f, 0.4109f, 0.2829f, 0.2037f, // pendeln_0bis5km,
0.0f, 0.1804f, 0.5053f, 0.6865f, 0.687f, 0.7003f, // haushalthatkinderunter10
    };
*/
#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"

inline constexpr std::array<float, 23 * 6> ActivityAmountUtilityPackedWeights{
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 0 | BASE: BASE
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: EmploymentCategory::FULLTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: EmploymentCategory::ANY_PARTTIME
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: EmploymentCategory::NOT_EARNING
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: EmploymentCategory::VOCATIONAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: EmploymentCategory::RETIRED
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | EMPLOYMENT: EmploymentCategory::STUDENT
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: EmploymentCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | AGE: AgeCategory::ageIn10to17
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: AgeCategory::ageIn18To25
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: AgeCategory::ageIn26To35
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: AgeCategory::ageIn36To50
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: AgeCategory::ageIn51to60
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: AgeCategory::ageIn61to70
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: AgeCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | AREA: AreaCategory::CONURBATION
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | AREA: AreaCategory::RURAL
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 | AREA: AreaCategory::OTHER
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | COMMUTE_DISTANCE: CommuteDistance::UNKNOWN
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | COMMUTE_DISTANCE: CommuteDistance::IN_0_TO_5KM
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 20 | COMMUTE_DISTANCE: CommuteDistance::OVER_50KM
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | HASMINORS: HASMINORS == false
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | HASMINORS: HASMINORS == true
};


inline constexpr auto ActivityAmountUtilitySimdWeights = fastchoice::pad_weights<8, 6>(ActivityAmountUtilityPackedWeights);

template<bool Padded>
struct ActivityAmountUtilityImpl {
    static constexpr std::size_t alternative_count = 6;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 23;
    static constexpr std::size_t category_count = 5;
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
    const float* __restrict weights =
        Padded ? ActivityAmountUtilitySimdWeights.data() : ActivityAmountUtilityPackedWeights.data();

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


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[areaRow * stride + a]
                + weights[commute_distanceRow * stride + a]
                + weights[hasminorsRow * stride + a];
        }
    }
};

using ActivityAmountUtility = ActivityAmountUtilityImpl<fastchoice::simd_padding>;
