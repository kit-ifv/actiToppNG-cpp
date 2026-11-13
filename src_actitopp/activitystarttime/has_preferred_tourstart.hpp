#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"

#include <array>

inline constexpr std::array<float, 304> HasPreferredTourStartUtilityPackedWeights{
    0.0f, 1.4166f, 4.4923f, 5.3296f, 5.3757f, 4.7193f, 3.5305f, 2.7473f, 3.283f, 3.0706f, 1.3601f, 1.5348f, 1.2217f, 1.2836f, 2.0529f, 0.6064f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 8.1463f, 8.0775f, 9.661f, 10.5099f, 10.2114f, 10.8371f, 10.9124f, 11.079f, 10.7897f, 10.8499f, 10.5742f, 11.1086f, 9.9601f, 1.2977f, 1.5595f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 9.3784f, 7.6829f, 8.5941f, 8.4106f, 6.3233f, 6.3454f, 5.1724f, 5.7114f, 5.4885f, 7.528f, 7.0052f, -2.529f, -1.7263f, 2.2583f, 3.3018f, // 8 | AGE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | AGE: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | AGE: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | AGE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | AGE: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 13 | AGE: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 14 | AGE: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | HAS_CHILDREN_UNDER18: 0
    0.0f, -1.2139f, -0.2609f, -0.1922f, 0.0574f, -0.1389f, -0.7788f, -0.7444f, -0.8914f, -0.4475f, -1.1668f, -0.2338f, -0.6639f, -0.1409f, -0.8069f, -1.3348f, // 16 | HAS_CHILDREN_UNDER18: 1
    0.0f, 0.2392f, 0.3725f, 0.2168f, 0.3245f, 0.6209f, 0.8167f, 0.7644f, 0.8731f, 0.9888f, 1.0194f, 0.9637f, 0.8631f, 0.9099f, 1.2407f, 1.2503f, // 17 | DAYS_WITH_PRE_TOURS: 0
    0.0f, -0.0224f, -0.1154f, -0.1284f, -0.0703f, -0.2453f, -0.3189f, -0.4134f, -0.6653f, -1.0677f, -0.7874f, -1.0404f, -1.0864f, -1.3289f, -1.8499f, -9.029f // 18 | DAYS_WITH_POST_TOURS: 0
};


inline constexpr auto HasPreferredTourStartUtilitySimdWeights = fastchoice::pad_weights<16, 16>(HasPreferredTourStartUtilityPackedWeights);

template<bool Padded>
struct HasPreferredTourStartUtilityImpl {
    static constexpr std::size_t alternative_count = 16;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 19;
    static constexpr std::size_t category_count = 3;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t AGE_OFFSET = 8;
    static constexpr std::size_t AGE_ROWS = 7;
    static constexpr std::size_t HAS_CHILDREN_UNDER18_OFFSET = 15;
    static constexpr std::size_t HAS_CHILDREN_UNDER18_ROWS = 2;
    static constexpr std::size_t DAYS_WITH_PRE_TOURS_OFFSET = 17;
    static constexpr std::size_t DAYS_WITH_PRE_TOURS_ROWS = 1;
    static constexpr std::size_t DAYS_WITH_POST_TOURS_OFFSET = 18;
    static constexpr std::size_t DAYS_WITH_POST_TOURS_ROWS = 1;
    const float* __restrict weights =
        Padded ? HasPreferredTourStartUtilitySimdWeights.data() : HasPreferredTourStartUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const Household &household,
        const mobility::MobilityWeek &mobilityWeek
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto ageCategoryIndex = static_cast<std::size_t>(person.age_category);
        assert(ageCategoryIndex < AGE_ROWS);
        const auto ageRow = AGE_OFFSET + ageCategoryIndex;

        const auto has_children_under18CategoryIndex = household.numMinorsBelow18 > 0;
        assert(has_children_under18CategoryIndex < HAS_CHILDREN_UNDER18_ROWS);
        const auto has_children_under18Row = HAS_CHILDREN_UNDER18_OFFSET + has_children_under18CategoryIndex;

        const float days_with_pre_toursValue = static_cast<float>(mobilityWeek.daysWithPrecursorTours());

        const float days_with_post_toursValue = static_cast<float>(mobilityWeek.daysWithSuccessorTours());


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[ageRow * stride + a]
                + weights[has_children_under18Row * stride + a]
                + days_with_pre_toursValue * weights[DAYS_WITH_PRE_TOURS_OFFSET * stride + a]
                + days_with_post_toursValue * weights[DAYS_WITH_POST_TOURS_OFFSET * stride + a];
        }
    }
};

using HasPreferredTourStartUtility = HasPreferredTourStartUtilityImpl<fastchoice::simd_padding>;
