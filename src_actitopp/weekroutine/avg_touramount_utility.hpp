//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_AVG_TOURAMOUNT_UTILITY_HPP
#define FASTCHOICEMODEL_AVG_TOURAMOUNT_UTILITY_HPP

#include "week_routine.hpp"


// Options are 1..4 (Kotlin: option(1) = 0.0, optionsIndexed(2..4)).
// Column c of a row therefore corresponds to option (c + 1);
// out[0] is option 1 and is always 0, out[1..3] are options 2..4.
inline constexpr std::array<float, 23 * 4> tourAmountWeights = {
    0.0f, -0.2683f, -2.9111f, -5.1338f, // 0 base,
    0.0f, -0.4042f, -1.399f, -1.7418f, // 1 employment FULLTIME,
    0.0f, 0.4274f, 0.3747f, -0.3285f, // 2 employment ANY_PARTTIME,
    0.0f, 0.0f, 0.0f, 0.0f, // 3 employment NOT_EARNING,
    0.0f, 0.0f, 0.0f, 0.0f, // 4 employment VOCATIONAL,
    0.0f, 0.0f, 0.0f, 0.0f, // 5 employment RETIRED,
    0.0f, 0.1331f, -0.9105f, -2.2448f, // 6 employment STUDENT,
    0.0f, 0.0f, 0.0f, 0.0f, // 7 employment OTHER,
    0.0f, 0.0f, 0.0f, 0.0f, // 8 age 10To17,
    0.0f, 0.0f, 0.0f, 0.0f, // 9 age 18To25,
    0.0f, 0.1219f, 1.0101f, 1.5401f, // 10 age 26To35,
    0.0f, 0.3386f, 1.453f, 2.1f, // 11 age 36To50,
    0.0f, 0.1542f, 0.9634f, 1.4808f, // 12 age 51to60,
    0.0f, 0.2268f, 0.7962f, 0.8747f, // 13 age 61to70,
    0.0f, 0.0f, 0.0f, 0.0f, // 14 age OTHER,
    0.0f, -0.1595f, -0.5179f, -0.4314f, // 15 area CONURBATION,
    0.0f, -0.438f, -0.5972f, -0.4502f, // 16 area RURAL,
    0.0f, 0.0f, 0.0f, 0.0f, // 17 area OTHER,
    0.0f, 0.0f, 0.0f, 0.0f, // 18 commute UNKNOWN,
    0.0f, 0.5536f, 0.5824f, 0.6899f, // 19 commute IN_0_TO_5KM,
    0.0f, -0.4031f, -0.9523f, -10.7277f, // 20 commute OVER_50KM,
    0.0f, 0.3813f, 0.9318f, 0.7007f, // 21 householdHasChildren (numMinorsUpTo10 > 0),
    0.0f, 0.191f, 0.435f, -0.0365f, // 22 isMale (gender == MALE),
};

struct TourAmountUtility {
    static constexpr std::size_t alternative_count = 4;

    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AREA_OFFSET = 15;
    static constexpr std::size_t COMMUTE_OFFSET = 18;
    static constexpr std::size_t CHILDREN_ROW = 21;
    static constexpr std::size_t MALE_ROW = 22;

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
        const auto commute_category =
                static_cast<std::size_t>(commuteDistanceCategory(person));
        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t ageRow = AGE_OFFSET + age_category;
        const std::size_t areaRow = AREA_OFFSET + area_category;
        const std::size_t commuteRow = COMMUTE_OFFSET + commute_category;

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
        const float isMale =
                person.gender == Gender::MALE ? 1.0f : 0.0f;

        out[0] = 0.0f; // option 1 (Kotlin: option(1) { 0.0 })
        for (std::size_t a = 1; a < N; ++a) {
            out[a] =
                    weights[a]
                    + weights[empRow * N + a]
                    + weights[ageRow * N + a]
                    + weights[areaRow * N + a]
                    + weights[commuteRow * N + a]
                    + hasChildren * weights[CHILDREN_ROW * N + a]
                    + isMale * weights[MALE_ROW * N + a];
        }
    }
};

#endif //FASTCHOICEMODEL_AVG_TOURAMOUNT_UTILITY_HPP
