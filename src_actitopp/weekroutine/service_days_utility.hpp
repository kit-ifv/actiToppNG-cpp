//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_SERVICE_DAYS_UTILITY_HPP
#define FASTCHOICEMODEL_SERVICE_DAYS_UTILITY_HPP
#include "week_routine.hpp"

//
// Layout (8 alternatives per row, column 0 is the fixed "no service days" option):
//
//  row  0      : base
//  row  1..7   : EmploymentCategory  [FULLTIME, ANY_PARTTIME, NOT_EARNING,
//                                    VOCATIONAL, RETIRED, STUDENT, OTHER]
//  row  8..14  : AgeCategory         [10To17, 18To25, 26To35, 36To50,
//                                    51to60, 61to70, OTHER]
//  row 15..17  : AreaCategory        [CONURBATION, RURAL, OTHER]
//  row 18      : householdHasChildren        (boolean covariate)
//  row 19      : householdAmountYouths       (numeric covariate)
//  row 20      : isMale                      (boolean covariate)
//
// Rows not used by the Kotlin model are filled with zeros so that
// indexing directly with the enum constants always hits a valid target.
//
inline constexpr std::array<float, 21 * 8> serviceDayWeights = {
    0.0f, -1.2172f, -2.179f, -3.0977f, -3.758f, -3.9756f, -5.3297f, -6.5684f, // 0 base,
    0.0f, -0.1229f, -0.2866f, -0.4666f, -0.7686f, -0.9124f, -0.6603f, -1.3006f, // 1 employment FULLTIME,
    0.0f, 0.2107f, 0.4389f, 0.7064f, 0.7016f, 0.2978f, 0.6219f, 0.2101f, // 2 employment ANY_PARTTIME,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 employment NOT_EARNING,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 employment VOCATIONAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 employment STUDENT,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER,
    0.0f, -1.2521f, -2.0616f, -3.08f, -4.2393f, -4.6221f, -3.9789f, -11.4473f, // 8 age 10To17,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 age 18To25,
    0.0f, -0.0203f, -0.0528f, 0.1707f, 0.6319f, 0.9999f, 1.0719f, 1.2377f, // 10 age 26To35,
    0.0f, 0.0688f, 0.3667f, 0.4437f, 0.8019f, 1.0698f, 1.1898f, 1.442f, // 11 age 36To50,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 age 51to60,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 age 61to70,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 age OTHER,
    0.0f, -0.1962f, -0.2582f, -0.3219f, -0.2717f, -0.2423f, -0.3103f, -0.347f, // 15 area CONURBATION,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 area RURAL,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 area OTHER,
    0.0f, 0.2955f, 0.4345f, 0.7027f, 1.4051f, 2.4615f, 1.653f, 1.0888f, // 18 householdHasChildren (numMinorsUpTo10 > 0),
    0.0f, 0.2413f, 0.4494f, 0.6039f, 0.6232f, 0.482f, 0.7116f, 0.7588f, // 19 householdAmountYouths (numMinorsBelow18),
    0.0f, 0.074f, 0.1216f, 0.2155f, -0.0667f, -0.6287f, -0.5425f, -0.5573f, // 20 isMale (gender == MALE),
};

struct ServiceDaysUtility {
    static constexpr std::size_t alternative_count = 8;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t CHILDREN_ROW = 18;
    static constexpr std::size_t YOUTHS_ROW = 19;
    static constexpr std::size_t MALE_ROW = 20;

    // Supplied externally, already flattened and ordered.
    const float *__restrict weights;

    void utilities(
        float *__restrict out,
        const Person &person,
        const Household &household
    ) const {
        constexpr std::size_t N = alternative_count;

        const auto employment_category =
                static_cast<std::size_t>(person.employment_category);
        const auto age_category =
                static_cast<std::size_t>(person.age_category);
        const auto area_category =
                static_cast<std::size_t>(household.area_category);

        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t ageRow = AGE_OFFSET + age_category;
        const std::size_t areaRow = AREA_OFFSET + area_category;

        const float hasChildren =
                household.numMinorsUpTo10 > 0 ? 1.0f : 0.0f;
        const float amountYouths =
                static_cast<float>(household.numMinorsBelow18);
        const float isMale =
                person.gender == Gender::MALE ? 1.0f : 0.0f;

        for (std::size_t a = 0; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[ageRow * N + a]
                    + weights[areaRow * N + a]
                    + hasChildren * weights[CHILDREN_ROW * N + a]
                    + amountYouths * weights[YOUTHS_ROW * N + a]
                    + isMale * weights[MALE_ROW * N + a]
            ;
        }
    }
};

#endif //FASTCHOICEMODEL_SERVICE_DAYS_UTILITY_HPP