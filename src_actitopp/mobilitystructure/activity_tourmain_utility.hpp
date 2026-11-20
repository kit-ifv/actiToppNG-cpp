#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"

#include <array>

inline constexpr std::array<float, 220> SideTourMainActivityUtilityPackedWeights{
    -1.7501f, 0.0f, -0.5772f, -0.3648f, -2.5271f, // 0 | BASE: 0
    -0.9697f, 0.0f, 0.0428f, 0.4146f, 0.5f, // 1 | EMPLOYMENT: 0
    -1.3653f, 0.0f, -0.0041f, 0.5462f, 0.4529f, // 2 | EMPLOYMENT: 1
    -0.1735f, 0.0f, 0.0147f, 0.5708f, -0.1959f, // 3 | EMPLOYMENT: 2
    -0.7533f, 0.0f, -0.2806f, 0.0453f, -0.7283f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    -0.3361f, 0.0f, -0.2357f, 0.0648f, -0.6008f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    -0.5263f, 0.0f, 0.0797f, -0.0518f, -0.7106f, // 12 | DAY: 4
    -1.3667f, 0.0f, -0.0465f, -0.996f, -3.0991f, // 13 | DAY: 5
    -1.9997f, 0.0f, -2.0657f, -1.2149f, -3.6256f, // 14 | DAY: 6
    1.1157f, 0.0f, -0.4049f, -0.2881f, 0.7486f, // 15 | MAIN_TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | MAIN_TOUR_ACTIVITY_TYPE: 1
    0.1578f, 0.0f, 0.1575f, 0.6828f, 0.3754f, // 17 | MAIN_TOUR_ACTIVITY_TYPE: 2
    -0.1555f, 0.0f, 0.2327f, 0.768f, 0.1499f, // 18 | MAIN_TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | MAIN_TOUR_ACTIVITY_TYPE: 4
    0.7885f, 0.0f, -0.3622f, -0.7766f, 0.4766f, // 20 | MAIN_TOUR_ACTIVITY_TYPE: 5
    0.9663f, 0.0f, 0.6183f, 0.6063f, 0.2895f, // 21 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 22 | TOUR_POSITION: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | TOUR_POSITION: 2
    0.8812f, 0.0f, 1.1478f, 0.1461f, 1.9136f, // 24 | TOUR_NUMBER: 0
    0.4393f, 0.0f, 0.8921f, 0.1155f, 0.6323f, // 25 | TOUR_NUMBER: 1
    0.1969f, 0.0f, 0.2871f, 0.0808f, 0.1368f, // 26 | TOUR_NUMBER: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 | TOUR_NUMBER: 3
    -18.317f, 0.0f, -0.2003f, 0.0342f, -0.0728f, // 28 | WORK_DAY_COUNT: 0
    -0.9385f, 0.0f, -0.115f, 0.0996f, -0.2758f, // 29 | WORK_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | WORK_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 31 | WORK_DAY_COUNT: 3
    -0.4234f, 0.0f, -0.0225f, -0.0521f, -18.0594f, // 32 | EDUCATION_DAY_COUNT: 0
    -0.305f, 0.0f, -0.1458f, -0.2836f, -0.7765f, // 33 | EDUCATION_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 34 | EDUCATION_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 35 | EDUCATION_DAY_COUNT: 3
    0.2598f, 0.0f, -18.7611f, 0.3509f, -0.34f, // 36 | SHOPPING_DAY_COUNT: 0
    0.1728f, 0.0f, -1.1941f, 0.1898f, -0.1335f, // 37 | SHOPPING_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 38 | SHOPPING_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 39 | SHOPPING_DAY_COUNT: 3
    -0.0111f, 0.0f, -0.0929f, -16.9907f, 0.1226f, // 40 | TRANSPORT_DAY_COUNT: 0
    0.0593f, 0.0f, -0.0387f, -1.3796f, 0.1842f, // 41 | TRANSPORT_DAY_COUNT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 42 | TRANSPORT_DAY_COUNT: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 43 | TRANSPORT_DAY_COUNT: 3
};


inline constexpr auto SideTourMainActivityUtilitySimdWeights = fastchoice::pad_weights<8, 5>(
    SideTourMainActivityUtilityPackedWeights);

template<bool Padded>
struct SideTourMainActivityUtilityImpl {
    static constexpr std::size_t alternative_count = 5;
    static constexpr std::size_t padded_alternative_count = 8;
    static constexpr std::size_t row_count = 44;
    static constexpr std::size_t category_count = 9;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t DAY_OFFSET = 8;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_OFFSET = 15;
    static constexpr std::size_t MAIN_TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t TOUR_POSITION_OFFSET = 21;
    static constexpr std::size_t TOUR_POSITION_ROWS = 3;
    static constexpr std::size_t TOUR_NUMBER_OFFSET = 24;
    static constexpr std::size_t TOUR_NUMBER_ROWS = 4;
    static constexpr std::size_t WORK_DAY_COUNT_OFFSET = 28;
    static constexpr std::size_t WORK_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t EDUCATION_DAY_COUNT_OFFSET = 32;
    static constexpr std::size_t EDUCATION_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t SHOPPING_DAY_COUNT_OFFSET = 36;
    static constexpr std::size_t SHOPPING_DAY_COUNT_ROWS = 4;
    static constexpr std::size_t TRANSPORT_DAY_COUNT_OFFSET = 40;
    static constexpr std::size_t TRANSPORT_DAY_COUNT_ROWS = 4;
    const float *__restrict weights =
            Padded ? SideTourMainActivityUtilitySimdWeights.data() : SideTourMainActivityUtilityPackedWeights.data();

    void utilities(
        float *__restrict out,
        const Person &person,
        const mobility::MobilityDraft &mobilityDraft,
        const WeekRoutine &routine,
        const mobility::TourDraft &tour,
        const mobility::DayDraft &day
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(day.index);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto main_tour_activity_typeCategoryIndex = static_cast<std::size_t>(day.main_type);
        assert(main_tour_activity_typeCategoryIndex < MAIN_TOUR_ACTIVITY_TYPE_ROWS);
        const auto main_tour_activity_typeRow = MAIN_TOUR_ACTIVITY_TYPE_OFFSET + main_tour_activity_typeCategoryIndex;

        const auto tour_positionCategoryIndex = static_cast<std::size_t>((tour.ordinal < day.main_tour - day.tours.begin
                                                                              ? 0u
                                                                              : tour.ordinal > day.main_tour - day.tours
                                                                                      .begin
                                                                                      ? 2u
                                                                                      : 1u));
        assert(tour_positionCategoryIndex < TOUR_POSITION_ROWS);
        const auto tour_positionRow = TOUR_POSITION_OFFSET + tour_positionCategoryIndex;

        const auto tour_numberCategoryIndex = static_cast<std::size_t>((tour.ordinal < 3 ? tour.ordinal : 3u));
        assert(tour_numberCategoryIndex < TOUR_NUMBER_ROWS);
        const auto tour_numberRow = TOUR_NUMBER_OFFSET + tour_numberCategoryIndex;

        const auto work_day_countCategoryIndex = static_cast<std::size_t>(
            routine.amountOfWorkingDays == 0
                ? 0
                : routine.amountOfWorkingDays == 1
                      ? 1
                      : routine.amountOfWorkingDays == 5
                            ? 2
                            : 3
        );
        assert(work_day_countCategoryIndex < WORK_DAY_COUNT_ROWS);
        const auto work_day_countRow = WORK_DAY_COUNT_OFFSET + work_day_countCategoryIndex;

        const auto education_day_countCategoryIndex = static_cast<std::size_t>(
           routine.amountOfEducationDays == 0
               ? 0
               : routine.amountOfEducationDays == 1
                     ? 1
                     : routine.amountOfEducationDays == 5
                           ? 2
                           : 3
       );
        assert(education_day_countCategoryIndex < EDUCATION_DAY_COUNT_ROWS);
        const auto education_day_countRow = EDUCATION_DAY_COUNT_OFFSET + education_day_countCategoryIndex;

        const auto shopping_day_countCategoryIndex = static_cast<std::size_t>(
           routine.amountOfShoppingDays == 0
               ? 0
               : routine.amountOfShoppingDays == 1
                     ? 1
                     : routine.amountOfShoppingDays == 5
                           ? 2
                           : 3
       );
        assert(shopping_day_countCategoryIndex < SHOPPING_DAY_COUNT_ROWS);
        const auto shopping_day_countRow = SHOPPING_DAY_COUNT_OFFSET + shopping_day_countCategoryIndex;

        const auto transport_day_countCategoryIndex = static_cast<std::size_t>(
           routine.amountOfServiceDays == 0
               ? 0
               : routine.amountOfServiceDays == 1
                     ? 1
                     : routine.amountOfServiceDays == 5
                           ? 2
                           : 3
       );
        assert(transport_day_countCategoryIndex < TRANSPORT_DAY_COUNT_ROWS);
        const auto transport_day_countRow = TRANSPORT_DAY_COUNT_OFFSET + transport_day_countCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                    weights[BASE_OFFSET * stride + a]
                    + weights[employmentRow * stride + a]
                    + weights[dayRow * stride + a]
                    + weights[main_tour_activity_typeRow * stride + a]
                    + weights[tour_positionRow * stride + a]
                    + weights[tour_numberRow * stride + a]
                    + weights[work_day_countRow * stride + a]
                    + weights[education_day_countRow * stride + a]
                    + weights[shopping_day_countRow * stride + a]
                    + weights[transport_day_countRow * stride + a];
        }
    }
};

using SideTourMainActivityUtility = SideTourMainActivityUtilityImpl<fastchoice::simd_padding>;
