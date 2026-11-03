//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_AVG_ACTIVITYAMOUNT_UTILITY_HPP
#define FASTCHOICEMODEL_AVG_ACTIVITYAMOUNT_UTILITY_HPP
#include "week_routine.hpp"

// Options are 1..6 (Kotlin: option(1) = 0.0, optionsIndexed(2..6)).
// Column c of a row corresponds to option (c + 1);
// out[0] is option 1 and is always 0, out[1..5] are options 2..6.
inline constexpr std::array<float, 21 * 8> activityAmountWeights = {
    0.0f, 0.3956f, -0.9043f, -2.5651f, -3.7358f, -4.6359f, 0.0f, 0.0f, // 0 base,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 employment FULLTIME,
    0.0f, 0.4052f, 0.679f, 0.8759f, 0.9369f, 0.9776f, 0.0f, 0.0f, // 2 employment ANY_PARTTIME (beruf_teilzeit),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 employment NOT_EARNING,
    0.0f, 0.2121f, 0.1893f, 0.9468f, 0.5735f, 0.3049f, 0.0f, 0.0f, // 4 employment VOCATIONAL (beruf_azubi),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED,
    0.0f, 0.3082f, 0.2746f, 0.2732f, 0.3443f, 0.5584f, 0.0f, 0.0f, // 6 employment STUDENT (beruf_schueler),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 age 10To17,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 age 18To25,
    0.0f, 0.4286f, 1.1473f, 1.6813f, 1.8968f, 2.0686f, 0.0f, 0.0f, // 10 age 26To35 (alter_26bis35),
    0.0f, 0.535f, 1.1567f, 1.7647f, 1.7846f, 1.8213f, 0.0f, 0.0f, // 11 age 36To50 (alter_36bis50),
    0.0f, 0.3188f, 0.6968f, 1.1197f, 1.0495f, 1.4204f, 0.0f, 0.0f, // 12 age 51to60 (alter_51bis60),
    0.0f, 0.3318f, 0.6427f, 0.8423f, 0.5129f, 0.4929f, 0.0f, 0.0f, // 13 age 61to70 (alter_61bis70),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 age OTHER,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 area CONURBATION,
    0.0f, -0.5865f, -0.6093f, -1.005f, -0.3769f, -0.0415f, 0.0f, 0.0f, // 16 area RURAL (Raumtyp_mobitopp_rural),
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 17 area OTHER,
    0.0f, -0.1666f, -0.4316f, -0.4089f, -0.3099f, -0.1946f, 0.0f, 0.0f, // 18 commuteOver50Km (pendeln_ueber50km),
    0.0f, 0.2628f, 0.3914f, 0.4109f, 0.2829f, 0.2037f, 0.0f, 0.0f, // 19 commuteIn0To5Km (pendeln_0bis5km),
    0.0f, 0.1804f, 0.5053f, 0.6865f, 0.687f, 0.7003f, 0.0f, 0.0f, // 20 householdHasChildren (haushalthatkinderunter10, numMinorsUpTo10 > 0),
};

struct ActivityAmountUtility {
    static constexpr std::size_t alternative_count = 6;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t COMMUTE_OVER_50KM_ROW = 18;
    static constexpr std::size_t COMMUTE_IN_0_TO_5KM_ROW = 19;
    static constexpr std::size_t CHILDREN_ROW = 20;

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

        // Kotlin: maxCommute.let {
        //     if (it < 0) -1 else if (it <= 5.0) 1 else if (it > 50) 2 else -1 }
        const float maxCommute = std::max(
                static_cast<float>(person.commutingDistanceWork),
                static_cast<float>(person.commutingDistanceEducation));
        const float commuteIn0To5Km =
                (maxCommute >= 0.0f && maxCommute <= 5.0f) ? 1.0f : 0.0f;
        const float commuteOver50Km =
                maxCommute > 50.0f ? 1.0f : 0.0f;

        const float hasChildren =
                household.numMinorsUpTo10 > 0 ? 1.0f : 0.0f;

        // out[0] = 0.0f; // option 1 (Kotlin: option(1) { 0.0 })
        for (std::size_t a = 0; a < 8; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[ageRow * N + a]
                    + weights[areaRow * N + a]
                    + commuteOver50Km * weights[COMMUTE_OVER_50KM_ROW * N + a]
                    + commuteIn0To5Km * weights[COMMUTE_IN_0_TO_5KM_ROW * N + a]
                    + hasChildren * weights[CHILDREN_ROW * N + a]
            ;
        }
    }
};

#endif //FASTCHOICEMODEL_AVG_ACTIVITYAMOUNT_UTILITY_HPP
