//
// Created by fi7528 on 30.10.2026.
//

#ifndef FASTCHOICEMODEL_WORKING_DAYS_UTILILTY_HPP
#define FASTCHOICEMODEL_WORKING_DAYS_UTILILTY_HPP
#include "week_routine.hpp"

struct WorkingDaysUtility {
    static constexpr std::size_t alternative_count = 8;
    static constexpr std::size_t feature_count = 15;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AREA_OFFSET = 15; // 3 rows
    static constexpr std::size_t CHILDREN_OFFSET = 18;
    static constexpr std::size_t MALE_OFFSET = 20;

    // Supplied externally, already flattened and ordered.
    const float* __restrict weights;

    void utilities(
        const std::size_t from,
        const std::size_t to,
        float* __restrict out,
        const Person &person,
        const Household &household
    ) const {
        constexpr std::size_t N = alternative_count;

        // Group-relative category indices; 0 means no matching category.
        const auto employment_category = static_cast<std::size_t>(person.employment_category);
        const auto age_category = static_cast<std::size_t>(person.age_category);
        const auto area_category = static_cast<std::size_t>(household.area_category);

        const std::size_t empRow = EMPLOYMENT_OFFSET + employment_category;
        const std::size_t ageRow = AGE_OFFSET + age_category;
        const std::size_t areaRow = AREA_OFFSET + area_category;
        const std::size_t childrenRow = CHILDREN_OFFSET + (household.numMinorsUpTo10 > 0);
        const std::size_t maleRow = MALE_OFFSET + (person.gender == Gender::MALE);


        for (std::size_t a = 0; a < 8; ++a) {
            out[a] =
                  weights[a]
                + weights[empRow * N + a]
                + weights[ageRow * N + a]
                + weights[areaRow * N + a]
                + weights[childrenRow * N + a]
                + weights[maleRow * N + a];
        }
    }
};
#endif //FASTCHOICEMODEL_WORKING_DAYS_UTILILTY_HPP
