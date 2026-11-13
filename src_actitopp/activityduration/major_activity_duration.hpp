#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "week_routine.hpp"
#include "activity_plan.hpp"
#include "cstddef"
#include "activity_plan_budgets.hpp"

#include <array>

inline constexpr std::array<float, 900> MajorActivityDurationUtilityPackedWeights{
    0.0f, 1.8022f, 4.1591f, 6.1005f, 6.5125f, 6.1722f, 6.1786f, 5.4611f, 5.6237f, 4.9042f, 4.2223f, 4.7568f, 3.2685f, 3.5058f, 6.2908f, // 0 | BASE: 0
    0.0f, 0.1191f, 0.2821f, 0.623f, 0.9938f, 1.186f, 1.3502f, 1.5241f, 1.4832f, 1.9743f, 2.0098f, 2.818f, 2.5426f, 2.5307f, 1.6666f, // 1 | EMPLOYMENT: 0
    0.0f, 0.0734f, 0.183f, 0.5231f, 0.7076f, 0.893f, 1.022f, 1.3494f, 1.2762f, 1.2007f, 0.4391f, 1.5571f, 2.0508f, 1.606f, 0.7844f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.1256f, 0.2487f, 0.7299f, 1.1723f, 1.3819f, 1.548f, 1.9123f, 1.5585f, 2.0777f, 1.6326f, 2.5664f, 2.8996f, 2.5395f, 1.9691f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.1256f, 0.2487f, 0.7299f, 1.1723f, 1.3819f, 1.548f, 1.9123f, 1.5585f, 2.0777f, 1.6326f, 2.5664f, 2.8996f, 2.5395f, 1.9691f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.1112f, 0.1623f, 0.1231f, 0.3181f, 0.7237f, 0.8649f, 1.3309f, 1.3465f, 1.5f, 0.9089f, 0.7809f, 1.4711f, 1.1293f, 1.2299f, // 12 | DAY: 4
    0.0f, -0.0526f, -0.079f, -0.2116f, -0.0576f, 0.4464f, 0.8585f, 1.2542f, 1.5285f, 1.5969f, 1.014f, 0.8534f, 1.5343f, 1.0333f, 1.5491f, // 13 | DAY: 5
    0.0f, -0.4361f, -0.4345f, -0.4651f, -0.4193f, -0.1632f, -0.1891f, 0.1879f, 0.1568f, 0.0888f, -0.2084f, -0.8065f, 0.9731f, -0.1743f, 0.2623f, // 14 | DAY: 6
    0.0f, -0.1306f, -0.2555f, -0.0757f, 0.1639f, 0.6585f, 1.1769f, 1.0159f, 1.1293f, 1.0412f, 2.0727f, 0.8355f, 1.3736f, 0.8452f, -0.53f, // 15 | ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | ACTIVITY_TYPE: 1
    0.0f, 0.3601f, -0.0336f, -0.7325f, -1.3988f, -1.4336f, -1.79f, -1.9141f, -1.8165f, -1.8835f, -0.893f, -2.0526f, -2.1249f, -0.0774f, -0.8133f, // 17 | ACTIVITY_TYPE: 2
    0.0f, -0.7079f, -1.4174f, -1.4666f, -1.6931f, -1.7285f, -1.4395f, -1.24f, -1.3275f, -1.203f, -0.8948f, -1.4944f, -0.5323f, 0.5407f, 0.3181f, // 18 | ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | ACTIVITY_TYPE: 4
    0.0f, 0.9541f, 1.3719f, 1.8109f, 1.3686f, 1.496f, 1.4827f, 1.6191f, 1.4966f, 1.4571f, 3.1937f, 1.7864f, 2.7232f, -9.9897f, 0.4143f, // 20 | ACTIVITY_TYPE: 5
    0.0f, -0.5342f, -0.5188f, -1.2664f, -1.8557f, -2.8356f, -3.6093f, -3.8328f, -4.7444f, -4.0369f, -5.9192f, -6.5021f, -19.0436f, -15.056f, -18.0829f, // 21 | WEEK_TIME_BUDGET: 0
    0.0f, -0.3493f, 0.0235f, -0.0939f, -0.7763f, -1.1214f, -1.7687f, -2.0973f, -3.0457f, -3.9189f, -4.5151f, -5.111f, -4.3327f, -4.2414f, -5.0423f, // 22 | WEEK_TIME_BUDGET: 1
    0.0f, -0.3068f, 0.0419f, 0.0428f, -0.3347f, -0.5998f, -0.9338f, -1.2093f, -1.6416f, -2.1642f, -2.5714f, -2.9076f, -4.3567f, -13.4068f, -6.3928f, // 23 | WEEK_TIME_BUDGET: 2
    0.0f, -0.2908f, 0.0593f, 0.1681f, 0.0236f, -0.1065f, -0.2121f, -0.179f, -0.7266f, -0.753f, -1.7838f, -2.0338f, -2.2926f, -1.9042f, -2.8743f, // 24 | WEEK_TIME_BUDGET: 3
    0.0f, -0.3469f, 0.0416f, 0.19f, 0.3412f, 0.3523f, 0.1561f, 0.3908f, 0.0285f, -0.1361f, -0.8951f, -1.0344f, -0.7674f, -0.4445f, -0.7604f, // 25 | WEEK_TIME_BUDGET: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 | WEEK_TIME_BUDGET: 5
    0.0f, -0.9444f, -1.7543f, -2.6108f, -3.6423f, -4.5373f, -5.1994f, -6.3653f, -6.1837f, -6.3245f, -14.616f, -5.1441f, -15.9215f, -12.2202f, -14.7229f, // 27 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 | TOUR_POSITION: 1
    0.0f, -0.9925f, -1.905f, -2.9627f, -3.7495f, -4.3363f, -4.7925f, -5.3189f, -5.7759f, -6.1098f, -6.7137f, -6.3474f, -5.7392f, -5.5066f, -5.4115f, // 29 | TOUR_POSITION: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | IS_LAST_TOUR: 0
    0.0f, 0.0153f, -0.0286f, 0.1338f, 0.4338f, 0.5916f, 0.7458f, 0.7905f, 0.7928f, 0.6509f, 2.0341f, 1.3539f, 2.5368f, 3.7217f, 3.7574f, // 31 | IS_LAST_TOUR: 1
    0.0f, -1.4715f, -2.2558f, -2.7257f, -2.9691f, -2.811f, -2.9979f, -3.0573f, -3.6156f, -3.4922f, -3.5956f, -3.8028f, -5.1441f, -6.1685f, -6.9343f, // 32 | ACTS_IN_TOUR: 0
    0.0f, -1.0846f, -1.6776f, -2.0543f, -2.1448f, -1.9444f, -2.2316f, -2.3725f, -2.7949f, -2.6563f, -2.9727f, -3.0508f, -3.9352f, -4.771f, -4.5566f, // 33 | ACTS_IN_TOUR: 1
    0.0f, -0.5496f, -0.7683f, -0.8641f, -0.8582f, -0.8449f, -1.02f, -0.8597f, -1.1601f, -1.1794f, -2.0336f, -2.0924f, -1.8465f, -2.9761f, -2.9322f, // 34 | ACTS_IN_TOUR: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 35 | ACTS_IN_TOUR: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 36 | ACTS_IN_TOUR: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 37 | NUM_ACTS_IN_DAY: 0
    0.0f, -0.0569f, -0.0774f, -0.2622f, -0.5099f, -0.7052f, -0.8f, -1.02f, -0.6705f, -0.6468f, -0.9018f, -1.447f, -0.8384f, -1.4157f, -1.1574f, // 38 | NUM_ACTS_IN_DAY: 1
    0.0f, -0.0502f, 0.0266f, 0.0475f, -0.0645f, -0.066f, -0.1488f, -0.1503f, 0.1357f, 0.1343f, -0.169f, -0.4621f, 0.1004f, -0.0993f, -0.1185f, // 39 | NUM_ACTS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 40 | NUM_ACTS_IN_DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 41 | NUM_ACTS_IN_DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 42 | NUM_ACTS_IN_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 43 | NUM_ACTS_IN_DAY: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 44 | NUM_TOURS_IN_DAY: 0
    0.0f, -0.00695f, 0.041f, 0.198f, 0.2964f, 0.3564f, 0.5f, 0.6481f, 0.6563f, 0.9445f, 0.4167f, 0.83f, 0.0793f, 0.1302f, 0.3673f, // 45 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 46 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 47 | NUM_TOURS_IN_DAY: 3
    0.0f, -0.2966f, -1.9512f, -3.9202f, -5.3789f, -8.0355f, -8.5641f, -20.3286f, -20.0732f, -19.9383f, -16.1727f, -17.6573f, -18.8667f, -18.4771f, -26.5653f, // 48 | AVERAGE_TIME_PER_ACTIVITY: 0
    0.0f, 0.6858f, -0.4291f, -1.9249f, -3.0698f, -4.6395f, -5.2264f, -6.4555f, -6.6031f, -18.1968f, -15.3761f, -5.4911f, -16.7528f, -16.6303f, -8.5938f, // 49 | AVERAGE_TIME_PER_ACTIVITY: 1
    0.0f, 0.7664f, 0.3709f, -0.6117f, -1.4895f, -2.3825f, -3.204f, -4.1982f, -4.4295f, -4.5253f, -4.5385f, -4.5882f, -4.1974f, -6.3766f, -6.8548f, // 50 | AVERAGE_TIME_PER_ACTIVITY: 2
    0.0f, 0.7429f, 0.514f, 0.2803f, -0.2865f, -1.0043f, -1.716f, -2.3351f, -2.3871f, -2.801f, -2.9559f, -3.3494f, -2.3672f, -3.4871f, -3.3156f, // 51 | AVERAGE_TIME_PER_ACTIVITY: 3
    0.0f, 0.853f, 0.5975f, 0.5694f, 0.5399f, -0.044f, -0.6519f, -1.1651f, -1.4586f, -1.8012f, -1.7159f, -2.1464f, -1.5226f, -2.4466f, -1.7476f, // 52 | AVERAGE_TIME_PER_ACTIVITY: 4
    0.0f, 0.737f, 0.8388f, 0.7466f, 0.7892f, 0.7817f, 0.2176f, -0.0874f, -0.3678f, -0.7214f, -1.3027f, -1.4261f, -2.0655f, -0.4786f, -0.9012f, // 53 | AVERAGE_TIME_PER_ACTIVITY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 54 | AVERAGE_TIME_PER_ACTIVITY: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 55 | AVERAGE_TIME_PER_ACTIVITY: 7
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 56 | AVERAGE_TIME_PER_ACTIVITY: 8
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 57 | AVERAGE_TIME_PER_ACTIVITY: 9
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 58 | AVERAGE_TIME_PER_ACTIVITY: 10
    0.0f, 0.308f, 0.6601f, 0.9f, 1.086f, 1.2714f, 1.2703f, 1.52f, 1.7356f, 1.8403f, 2.8849f, 2.7083f, 2.7619f, 2.447f, 2.4448f // 59 | ACTIVITY_COUNT_PER_PURPOSE_DAY: 0
};


inline constexpr auto MajorActivityDurationUtilitySimdWeights = fastchoice::pad_weights<16, 15>(MajorActivityDurationUtilityPackedWeights);

template<bool Padded>
struct MajorActivityDurationUtilityImpl {
    static constexpr std::size_t alternative_count = 15;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 60;
    static constexpr std::size_t category_count = 10;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t EMPLOYMENT_OFFSET = 1;
    static constexpr std::size_t EMPLOYMENT_ROWS = 7;
    static constexpr std::size_t DAY_OFFSET = 8;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t ACTIVITY_TYPE_OFFSET = 15;
    static constexpr std::size_t ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t WEEK_TIME_BUDGET_OFFSET = 21;
    static constexpr std::size_t WEEK_TIME_BUDGET_ROWS = 6;
    static constexpr std::size_t TOUR_POSITION_OFFSET = 27;
    static constexpr std::size_t TOUR_POSITION_ROWS = 3;
    static constexpr std::size_t IS_LAST_TOUR_OFFSET = 30;
    static constexpr std::size_t IS_LAST_TOUR_ROWS = 2;
    static constexpr std::size_t ACTS_IN_TOUR_OFFSET = 32;
    static constexpr std::size_t ACTS_IN_TOUR_ROWS = 5;
    static constexpr std::size_t NUM_ACTS_IN_DAY_OFFSET = 37;
    static constexpr std::size_t NUM_ACTS_IN_DAY_ROWS = 7;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 44;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_OFFSET = 48;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_ROWS = 11;
    static constexpr std::size_t ACTIVITY_COUNT_PER_PURPOSE_DAY_OFFSET = 59;
    static constexpr std::size_t ACTIVITY_COUNT_PER_PURPOSE_DAY_ROWS = 1;
    const float* __restrict weights =
        Padded ? MajorActivityDurationUtilitySimdWeights.data() : MajorActivityDurationUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const Person &person,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex,
        mobility::Index activityIndex,
        const mobility::TimeBudgets &budgets
    ) const {
        const auto employmentCategoryIndex = static_cast<std::size_t>(person.employment_category);
        assert(employmentCategoryIndex < EMPLOYMENT_ROWS);
        const auto employmentRow = EMPLOYMENT_OFFSET + employmentCategoryIndex;

        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.activities[activityIndex].type);
        assert(activity_typeCategoryIndex < ACTIVITY_TYPE_ROWS);
        const auto activity_typeRow = ACTIVITY_TYPE_OFFSET + activity_typeCategoryIndex;

        const auto week_time_budgetCategoryIndex = static_cast<std::size_t>(budgets.getCategoryIndex(
    mobilityWeek.activities[activityIndex].type
));
        assert(week_time_budgetCategoryIndex < WEEK_TIME_BUDGET_ROWS);
        const auto week_time_budgetRow = WEEK_TIME_BUDGET_OFFSET + week_time_budgetCategoryIndex;

        const auto tour_positionCategoryIndex = static_cast<std::size_t>((tourIndex < mobilityWeek.days[dayIndex].main_tour ? 0u :
        tourIndex > mobilityWeek.days[dayIndex].main_tour ? 2u : 1u));
        assert(tour_positionCategoryIndex < TOUR_POSITION_ROWS);
        const auto tour_positionRow = TOUR_POSITION_OFFSET + tour_positionCategoryIndex;

        const auto is_last_tourCategoryIndex = tourIndex + 1 == mobilityWeek.days[dayIndex].tours.end;
        assert(is_last_tourCategoryIndex < IS_LAST_TOUR_ROWS);
        const auto is_last_tourRow = IS_LAST_TOUR_OFFSET + is_last_tourCategoryIndex;

        const auto acts_in_tourCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 4 ? n - 1 : 4u;
    })(mobilityWeek.tours[tourIndex].activities.size()));
        assert(acts_in_tourCategoryIndex < ACTS_IN_TOUR_ROWS);
        const auto acts_in_tourRow = ACTS_IN_TOUR_OFFSET + acts_in_tourCategoryIndex;

        const auto num_acts_in_dayCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 6 ? n - 1 : 6u;
    })(mobilityWeek.days[dayIndex].mobile_activity_count));
        assert(num_acts_in_dayCategoryIndex < NUM_ACTS_IN_DAY_ROWS);
        const auto num_acts_in_dayRow = NUM_ACTS_IN_DAY_OFFSET + num_acts_in_dayCategoryIndex;

        const auto num_tours_in_dayCategoryIndex = static_cast<std::size_t>(([](auto n) {
        return n >= 1 && n <= 3 ? n - 1 : 3u;
    })(mobilityWeek.days[dayIndex].tours.size()));
        assert(num_tours_in_dayCategoryIndex < NUM_TOURS_IN_DAY_ROWS);
        const auto num_tours_in_dayRow = NUM_TOURS_IN_DAY_OFFSET + num_tours_in_dayCategoryIndex;

        const auto average_time_per_activityCategoryIndex = static_cast<std::size_t>(budgets.averageTimeCategory(
    mobilityWeek.activities[activityIndex].type,
    dayIndex,
    mobilityWeek.tracker
));
        assert(average_time_per_activityCategoryIndex < AVERAGE_TIME_PER_ACTIVITY_ROWS);
        const auto average_time_per_activityRow = AVERAGE_TIME_PER_ACTIVITY_OFFSET + average_time_per_activityCategoryIndex;

        const float activity_count_per_purpose_dayValue = static_cast<float>(static_cast<float>(
        mobilityWeek.tracker.countActivities(
            mobilityWeek.activities[activityIndex].type
        ) == mobilityWeek.tracker.countDays(
            mobilityWeek.activities[activityIndex].type
        )
    ));


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[employmentRow * stride + a]
                + weights[dayRow * stride + a]
                + weights[activity_typeRow * stride + a]
                + weights[week_time_budgetRow * stride + a]
                + weights[tour_positionRow * stride + a]
                + weights[is_last_tourRow * stride + a]
                + weights[acts_in_tourRow * stride + a]
                + weights[num_acts_in_dayRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[average_time_per_activityRow * stride + a]
                + activity_count_per_purpose_dayValue * weights[ACTIVITY_COUNT_PER_PURPOSE_DAY_OFFSET * stride + a];
        }
    }
};

using MajorActivityDurationUtility = MajorActivityDurationUtilityImpl<fastchoice::simd_padding>;
