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

inline constexpr std::array<float, 870> LeadActivityDurationUtilityPackedWeights{
    0.0f, 2.9133f, 3.7862f, 4.5209f, 3.9433f, 2.5525f, 1.6873f, 1.4211f, 1.5234f, 1.5277f, 1.4286f, 1.2439f, 0.114f, 0.00192f, 1.2551f, // 0 | BASE: 0
    0.0f, -0.0113f, -0.00222f, 0.0178f, 0.2047f, 0.2724f, 0.4591f, 0.5502f, 0.5357f, 0.6653f, 0.9628f, 1.1486f, 1.2462f, 1.1238f, 1.1815f, // 1 | EMPLOYMENT: 0
    0.0f, 0.056f, 0.0662f, 0.164f, 0.3609f, 0.5313f, 0.7328f, 0.5456f, 0.5442f, 0.3298f, 0.3001f, 0.3299f, 0.6541f, 0.2457f, 0.7809f, // 2 | EMPLOYMENT: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | EMPLOYMENT: 2
    0.0f, 0.0605f, -0.0636f, 0.0128f, 0.3773f, 0.5533f, 0.6612f, 0.8347f, 0.7167f, 0.6399f, 1.1365f, 1.2063f, 1.3604f, 0.7734f, 1.2017f, // 4 | EMPLOYMENT: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | EMPLOYMENT: 4
    0.0f, 0.0605f, -0.0636f, 0.0128f, 0.3773f, 0.5533f, 0.6612f, 0.8347f, 0.7167f, 0.6399f, 1.1365f, 1.2063f, 1.3604f, 0.7734f, 1.2017f, // 6 | EMPLOYMENT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 7 | EMPLOYMENT: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 8 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 10 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 11 | DAY: 3
    0.0f, 0.0559f, 0.1335f, 0.101f, 0.1597f, 0.2488f, 0.2838f, 0.3149f, 0.202f, -0.1857f, -0.824f, -1.2951f, -1.2498f, -1.2149f, -0.6502f, // 12 | DAY: 4
    0.0f, -0.0965f, -0.1917f, -0.1262f, 0.1754f, 0.4059f, 0.5607f, 0.4724f, 0.8505f, 0.6224f, 0.083f, -0.4296f, -0.0182f, 0.5218f, 0.817f, // 13 | DAY: 5
    0.0f, -0.854f, -0.9674f, -0.5546f, -0.3671f, -0.3181f, -0.5024f, -0.5336f, -0.5072f, -0.7095f, -1.1828f, -1.7704f, -1.8538f, -1.4627f, -0.7185f, // 14 | DAY: 6
    0.0f, -0.0268f, -0.1487f, 0.3479f, 0.9917f, 1.9436f, 2.5841f, 2.7824f, 2.611f, 2.5986f, 2.9863f, 2.7281f, 2.4937f, 2.2102f, 0.4391f, // 15 | ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 16 | ACTIVITY_TYPE: 1
    0.0f, -0.0813f, -0.7065f, -1.2414f, -1.643f, -1.8467f, -1.9643f, -1.9702f, -2.6227f, -3.0938f, -3.5573f, -4.5271f, -4.9222f, -3.2477f, -3.5946f, // 17 | ACTIVITY_TYPE: 2
    0.0f, -1.113f, -2.1128f, -2.1314f, -1.9375f, -1.6626f, -1.7051f, -1.5195f, -1.5953f, -1.9728f, -1.944f, -2.5951f, -2.508f, -2.1066f, -0.8039f, // 18 | ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 19 | ACTIVITY_TYPE: 4
    0.0f, 0.8533f, 0.3284f, 1.9518f, 2.3973f, 3.4586f, 4.1144f, 5.093f, 4.3512f, 4.676f, 4.167f, 3.3832f, 2.7809f, 3.034f, 0.6015f, // 20 | ACTIVITY_TYPE: 5
    0.0f, -1.5686f, -1.7316f, -2.6595f, -3.4683f, -4.8095f, -5.8846f, -7.0059f, -6.9472f, -7.3288f, -7.6482f, -7.8899f, -9.9691f, -18.7415f, -19.3778f, // 21 | WEEK_TIME_BUDGET: 0
    0.0f, -0.9838f, -0.8075f, -1.2045f, -2.0174f, -2.3032f, -3.2664f, -4.1505f, -4.7264f, -4.8895f, -5.6204f, -5.9859f, -5.205f, -5.2836f, -8.1239f, // 22 | WEEK_TIME_BUDGET: 1
    0.0f, -0.7939f, -0.2975f, -0.5395f, -1.0666f, -1.3875f, -2.1136f, -2.7208f, -3.1562f, -3.377f, -3.7317f, -3.7863f, -4.4238f, -5.2285f, -7.432f, // 23 | WEEK_TIME_BUDGET: 2
    0.0f, -0.653f, -0.0212f, -0.1697f, -0.4548f, -0.6454f, -0.8558f, -1.347f, -1.746f, -1.8026f, -2.2052f, -2.5881f, -2.5319f, -2.4355f, -3.9944f, // 24 | WEEK_TIME_BUDGET: 3
    0.0f, -0.5889f, 0.1276f, 0.0967f, 0.0685f, 0.0275f, -0.1646f, -0.3361f, -0.5972f, -0.5472f, -0.6762f, -0.7306f, -1.0888f, -1.3992f, -1.3535f, // 25 | WEEK_TIME_BUDGET: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 26 | WEEK_TIME_BUDGET: 5
    0.0f, -1.0836f, -1.6688f, -2.6741f, -3.6748f, -4.406f, -5.1871f, -6.4151f, -6.5265f, -7.0464f, -6.8346f, -6.8978f, -6.5178f, -14.0454f, -13.5106f, // 27 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 | TOUR_POSITION: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 29 | TOUR_POSITION: 2
    0.0f, -1.5686f, -2.0318f, -2.3122f, -2.6966f, -2.4648f, -2.1614f, -1.6357f, -1.6881f, -1.471f, -0.6574f, -0.3325f, -1.3249f, -1.8622f, -11.6978f, // 30 | ACTS_IN_TOUR: 0
    0.0f, -1.1977f, -1.3761f, -1.5862f, -1.9702f, -1.8424f, -1.7229f, -1.4847f, -1.1571f, -1.0961f, -0.3635f, -0.2237f, -0.9213f, -1.3452f, -11.7334f, // 31 | ACTS_IN_TOUR: 1
    0.0f, -0.2267f, -0.4176f, -0.4021f, -0.5991f, -0.533f, -0.2787f, -0.00164f, 0.0955f, 0.1495f, 0.5471f, 0.6695f, 0.2461f, 0.4471f, -10.5457f, // 32 | ACTS_IN_TOUR: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 33 | ACTS_IN_TOUR: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 34 | ACTS_IN_TOUR: 4
    0.0f, 0.6775f, 0.6025f, 0.1572f, -0.5844f, -1.3289f, -1.7395f, -1.8713f, -1.5559f, -1.3522f, -1.429f, -1.1765f, 0.4119f, 0.7689f, 8.5239f, // 35 | NUM_ACTS_IN_DAY: 0
    0.0f, 0.3716f, 0.5337f, 0.3389f, 0.1068f, -0.1036f, -0.068f, -0.1036f, 0.0369f, 0.2779f, 0.2396f, 0.444f, 1.5192f, 1.4321f, 10.1958f, // 36 | NUM_ACTS_IN_DAY: 1
    0.0f, 0.1826f, 0.408f, 0.387f, 0.2447f, 0.1897f, 0.2446f, 0.2418f, 0.2917f, 0.4873f, 0.3829f, 0.4242f, 0.9936f, 0.33f, 9.9853f, // 37 | NUM_ACTS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 38 | NUM_ACTS_IN_DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 39 | NUM_ACTS_IN_DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 40 | NUM_ACTS_IN_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 41 | NUM_ACTS_IN_DAY: 6
    0.0f, -1.2306f, -1.2545f, -1.3472f, -0.9721f, -0.3334f, 0.00157f, 0.2812f, 0.5053f, 0.8899f, 1.378f, 1.6625f, 1.7677f, 1.5951f, 3.3756f, // 42 | NUM_TOURS_IN_DAY: 0
    0.0f, -0.0606f, 0.1266f, 0.3711f, 0.5156f, 0.7403f, 0.7804f, 0.7995f, 0.9713f, 1.1089f, 1.3659f, 1.5354f, 1.6488f, 1.4823f, 1.3649f, // 43 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 44 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 45 | NUM_TOURS_IN_DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 46 | AVERAGE_TIME_PER_ACTIVITY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 47 | AVERAGE_TIME_PER_ACTIVITY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 48 | AVERAGE_TIME_PER_ACTIVITY: 2
    0.0f, 0.1704f, 0.4558f, 1.5169f, 2.1385f, 2.5004f, 2.4093f, 1.8587f, 1.1143f, -0.00513f, -1.5405f, -2.2634f, -2.1635f, -1.5683f, -1.235f, // 49 | AVERAGE_TIME_PER_ACTIVITY: 3
    0.0f, -0.0119f, 0.2366f, 1.3563f, 2.7112f, 3.3319f, 3.5205f, 3.0255f, 2.0716f, 0.9976f, -0.4172f, -1.3812f, -1.1763f, -1.946f, -0.6909f, // 50 | AVERAGE_TIME_PER_ACTIVITY: 4
    0.0f, -0.2261f, -0.1773f, 1.0389f, 2.3086f, 3.7495f, 3.9711f, 3.5807f, 2.6917f, 1.595f, -0.00185f, -0.5185f, -0.9222f, -0.7435f, -0.1578f, // 51 | AVERAGE_TIME_PER_ACTIVITY: 5
    0.0f, 0.2721f, 0.00533f, 1.0724f, 2.2817f, 3.4247f, 4.892f, 4.1872f, 3.1712f, 2.1321f, 0.921f, 0.2336f, -0.1475f, 0.0502f, 0.4535f, // 52 | AVERAGE_TIME_PER_ACTIVITY: 6
    0.0f, -0.6737f, -0.5493f, 0.2817f, 1.4638f, 2.5139f, 3.5154f, 4.1073f, 2.8749f, 1.6712f, 0.1174f, -0.4825f, -0.1688f, 0.0237f, -0.3847f, // 53 | AVERAGE_TIME_PER_ACTIVITY: 7
    0.0f, -0.0297f, 0.0108f, 0.3396f, 1.2753f, 2.2068f, 3.1342f, 3.5957f, 3.8189f, 2.5682f, 0.8113f, -0.1505f, -0.2418f, 0.1926f, 0.4349f, // 54 | AVERAGE_TIME_PER_ACTIVITY: 8
    0.0f, -0.0738f, -0.1883f, 0.6864f, 0.841f, 1.8668f, 2.7399f, 2.7985f, 2.9614f, 3.1359f, 1.639f, 0.6681f, 0.2673f, -0.0518f, 0.2821f, // 55 | AVERAGE_TIME_PER_ACTIVITY: 9
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 56 | AVERAGE_TIME_PER_ACTIVITY: 10
    0.0f, 0.6015f, 1.0886f, 1.3797f, 1.7222f, 1.9311f, 2.128f, 2.2505f, 2.5275f, 2.6938f, 2.8408f, 2.6507f, 2.3764f, 2.3142f, 2.6321f // 57 | ACTIVITY_COUNT_PER_PURPOSE_DAY: 0
};


inline constexpr auto LeadActivityDurationUtilitySimdWeights = fastchoice::pad_weights<16, 15>(LeadActivityDurationUtilityPackedWeights);

template<bool Padded>
struct LeadActivityDurationUtilityImpl {
    static constexpr std::size_t alternative_count = 15;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 58;
    static constexpr std::size_t category_count = 9;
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
    static constexpr std::size_t ACTS_IN_TOUR_OFFSET = 30;
    static constexpr std::size_t ACTS_IN_TOUR_ROWS = 5;
    static constexpr std::size_t NUM_ACTS_IN_DAY_OFFSET = 35;
    static constexpr std::size_t NUM_ACTS_IN_DAY_ROWS = 7;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 42;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_OFFSET = 46;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_ROWS = 11;
    static constexpr std::size_t ACTIVITY_COUNT_PER_PURPOSE_DAY_OFFSET = 57;
    static constexpr std::size_t ACTIVITY_COUNT_PER_PURPOSE_DAY_ROWS = 1;
    const float* __restrict weights =
        Padded ? LeadActivityDurationUtilitySimdWeights.data() : LeadActivityDurationUtilityPackedWeights.data();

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
                + weights[acts_in_tourRow * stride + a]
                + weights[num_acts_in_dayRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[average_time_per_activityRow * stride + a]
                + activity_count_per_purpose_dayValue * weights[ACTIVITY_COUNT_PER_PURPOSE_DAY_OFFSET * stride + a];
        }
    }
};

using LeadActivityDurationUtility = LeadActivityDurationUtilityImpl<fastchoice::simd_padding>;
