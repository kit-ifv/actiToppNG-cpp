#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include "choice_config.hpp"
#include "activity_plan.hpp"
#include "cstddef"
#include "activity_plan_budgets.hpp"

#include <array>

inline constexpr std::array<float, 885> MinorActivityDurationUtilityPackedWeights{
    0.0f, -0.5672f, 0.2095f, 0.6407f, -0.1102f, -1.6345f, -10.0325f, -11.6719f, -13.6203f, -15.2629f, -14.4972f, -15.0095f, -17.4957f, -16.4033f, -15.6044f, // 0 | BASE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 1 | DAY: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 2 | DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 3 | DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 4 | DAY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 5 | DAY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 6 | DAY: 5
    0.0f, -0.5397f, -0.5572f, -0.4219f, -0.3919f, -0.8637f, -0.7218f, 0.1358f, -0.5631f, 0.3793f, -0.195f, 0.4566f, 0.5406f, -9.5699f, 0.2256f, // 7 | DAY: 6
    0.0f, 0.312f, 0.0778f, 0.0468f, 0.0667f, 0.5634f, 0.8002f, 0.858f, 1.3866f, 1.7187f, 2.4411f, 0.9122f, 1.0854f, -0.2192f, -0.9029f, // 8 | ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 9 | ACTIVITY_TYPE: 1
    0.0f, 0.6187f, 0.4243f, -0.1837f, -0.5258f, -0.1563f, -0.6826f, -0.0569f, -0.0302f, -0.2028f, -9.0485f, -8.8722f, 0.4234f, -0.4391f, -0.2692f, // 10 | ACTIVITY_TYPE: 2
    0.0f, -0.0898f, -0.6455f, -0.8283f, -0.8898f, -0.6779f, -0.923f, -0.7904f, -0.4176f, 0.7979f, -0.7107f, -7.2895f, -7.5555f, -5.9799f, -1.3723f, // 11 | ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 12 | ACTIVITY_TYPE: 4
    0.0f, 0.0852f, 0.0666f, 0.6223f, 0.4506f, 0.7653f, 0.7524f, 2.0199f, 1.6784f, 2.9852f, 1.9649f, 2.6997f, 2.5262f, -8.2578f, -10.1763f, // 13 | ACTIVITY_TYPE: 5
    0.0f, 0.0302f, 0.0424f, -0.1861f, -0.2139f, -0.3598f, -0.4972f, -1.2213f, -2.5397f, -1.3044f, -2.4295f, -0.7293f, -0.8236f, 1.4089f, 0.7408f, // 14 | TOUR_ACTIVITY_TYPE: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 15 | TOUR_ACTIVITY_TYPE: 1
    0.0f, 0.025f, -0.1204f, -0.5328f, -0.6409f, -0.765f, -0.6035f, -0.6475f, -0.4922f, -1.4108f, -0.192f, 0.8234f, -1.0172f, 0.773f, 0.2172f, // 16 | TOUR_ACTIVITY_TYPE: 2
    0.0f, -0.2027f, -0.1484f, -0.2976f, -0.5585f, -0.3926f, -0.4018f, -0.0785f, -1.1702f, -10.0562f, 0.2594f, -8.4131f, -0.0487f, -6.1865f, -10.3147f, // 17 | TOUR_ACTIVITY_TYPE: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 18 | TOUR_ACTIVITY_TYPE: 4
    0.0f, -0.0857f, -0.0318f, 0.0355f, -0.00179f, -0.4429f, -0.3262f, -1.461f, -1.0219f, -1.7647f, -1.1887f, -8.9399f, -7.816f, -5.2717f, -9.6669f, // 19 | TOUR_ACTIVITY_TYPE: 5
    0.0f, -0.5017f, -0.9604f, -1.7098f, -2.7949f, -3.4152f, -3.4789f, -9.8571f, -9.9061f, -10.8642f, -10.2584f, -9.2439f, -8.7419f, -8.7269f, -12.5285f, // 20 | TOUR_POSITION: 0
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 21 | TOUR_POSITION: 1
    0.0f, -0.335f, -0.6214f, -0.8837f, -1.2331f, -1.9467f, -1.1029f, -0.8636f, -0.6065f, -0.5523f, -0.5511f, -9.2529f, -0.7097f, -8.6518f, -1.3727f, // 22 | TOUR_POSITION: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 23 | ACTIVITY_BEFORE_MAIN: 0
    0.0f, -0.2541f, -0.3089f, -0.3603f, -0.6151f, -0.5242f, -0.3025f, -0.5406f, -0.7542f, -0.0447f, -0.7006f, 0.1907f, 0.2276f, 1.036f, -0.1909f, // 24 | ACTIVITY_BEFORE_MAIN: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 25 | ACTS_IN_TOUR: 0
    0.0f, -0.0145f, 0.0393f, 0.2423f, 0.1664f, -0.1097f, -0.2456f, -0.1895f, -1.45f, 0.9579f, 0.0386f, -6.6983f, 1.2629f, -6.728f, -0.2055f, // 26 | ACTS_IN_TOUR: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 27 | ACTS_IN_TOUR: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 28 | ACTS_IN_TOUR: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 29 | ACTS_IN_TOUR: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 30 | NUM_ACTS_IN_DAY: 0
    0.0f, 0.1595f, -0.0416f, -0.1638f, 0.058f, 0.7437f, 1.0504f, 1.1768f, 3.1188f, -0.988f, 0.752f, 5.5823f, -2.1522f, -2.6963f, -2.3974f, // 31 | NUM_ACTS_IN_DAY: 1
    0.0f, 0.1533f, 0.0451f, -0.0172f, 0.1232f, 0.3842f, 0.4298f, 0.439f, 1.0276f, 0.0317f, 0.3023f, -1.2244f, -0.9174f, -8.6121f, -1.3892f, // 32 | NUM_ACTS_IN_DAY: 2
    0.0f, 0.1232f, 0.0175f, 0.0573f, 0.1871f, 0.468f, 0.1353f, 0.4859f, 0.5616f, 0.3263f, 0.6149f, -0.4693f, -0.6635f, -0.4917f, -1.9723f, // 33 | NUM_ACTS_IN_DAY: 3
    0.0f, 0.088f, 0.00977f, 0.0241f, 0.2012f, 0.3069f, -0.1496f, 0.0497f, 0.7906f, 0.915f, 0.1955f, -0.2948f, -1.0544f, -8.7361f, -1.0193f, // 34 | NUM_ACTS_IN_DAY: 4
    0.0f, 0.0169f, 0.0327f, 0.0755f, 0.088f, 0.0916f, -0.5244f, 0.5926f, 1.4425f, 0.4569f, 0.4582f, 0.7976f, -0.4866f, -8.6216f, -0.3302f, // 35 | NUM_ACTS_IN_DAY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 36 | NUM_ACTS_IN_DAY: 6
    0.0f, -0.0691f, -0.0497f, 0.2465f, 0.5627f, 0.6645f, 0.943f, 1.2491f, 1.0827f, 1.9567f, 0.9823f, 1.1194f, 2.1984f, -0.1441f, 1.2797f, // 37 | NUM_TOURS_IN_DAY: 0
    0.0f, 0.0163f, 0.0527f, 0.1588f, 0.3611f, 0.4276f, 0.4022f, 0.3506f, 0.2902f, 0.7357f, -0.5179f, -0.3812f, 0.7363f, -8.732f, 0.6281f, // 38 | NUM_TOURS_IN_DAY: 1
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 39 | NUM_TOURS_IN_DAY: 2
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 40 | NUM_TOURS_IN_DAY: 3
    0.0f, -1.2519f, -2.8068f, -4.7112f, -6.8842f, -8.0044f, -11.1228f, -5.4827f, -11.3406f, -12.0453f, -10.8507f, -8.6979f, -10.6668f, -13.2529f, -14.9851f, // 41 | AVERAGE_TIME_PER_ACTIVITY: 0
    0.0f, -0.2268f, -1.2738f, -2.627f, -4.3133f, -5.7737f, -5.5175f, -5.3454f, -10.9093f, -11.331f, -8.8366f, -6.1782f, -11.2282f, -10.5276f, -13.9949f, // 42 | AVERAGE_TIME_PER_ACTIVITY: 1
    0.0f, -0.17f, -0.356f, -1.2217f, -2.3032f, -3.4341f, -3.7375f, -3.8187f, -2.4383f, -11.0005f, -1.9848f, -10.797f, -2.3844f, -2.4958f, -13.2962f, // 43 | AVERAGE_TIME_PER_ACTIVITY: 2
    0.0f, -0.00124f, -0.054f, -0.2956f, -0.9683f, -1.6629f, -2.0416f, -2.0283f, -1.5086f, -1.9795f, -3.4394f, -1.4447f, -1.8131f, -9.9963f, -2.5368f, // 44 | AVERAGE_TIME_PER_ACTIVITY: 3
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 45 | AVERAGE_TIME_PER_ACTIVITY: 4
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 46 | AVERAGE_TIME_PER_ACTIVITY: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 47 | AVERAGE_TIME_PER_ACTIVITY: 6
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 48 | AVERAGE_TIME_PER_ACTIVITY: 7
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 49 | AVERAGE_TIME_PER_ACTIVITY: 8
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 50 | AVERAGE_TIME_PER_ACTIVITY: 9
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, // 51 | AVERAGE_TIME_PER_ACTIVITY: 10
    0.0f, 0.1687f, 0.1345f, 0.2311f, 0.7024f, 1.7693f, 9.2974f, 8.5462f, -0.5717f, -0.1639f, 0.0493f, -0.0779f, 0.6924f, 1.367f, 2.3993f, // 52 | DURATION_MAINACT: 0
    0.0f, 0.1458f, 0.0523f, 0.1809f, 0.4896f, 1.1678f, 8.5565f, 9.4057f, 9.8408f, -0.2036f, 0.0805f, 0.0314f, 0.7131f, 1.6039f, 2.3955f, // 53 | DURATION_MAINACT: 1
    0.0f, 0.057f, -0.0461f, 0.1154f, 0.1111f, 0.7455f, 7.9676f, 9.0382f, 10.0836f, 10.1175f, 10.0514f, 0.222f, 0.7178f, 1.8404f, 2.192f, // 54 | DURATION_MAINACT: 2
    0.0f, -0.0224f, -0.0923f, -0.1553f, 0.1126f, 0.9106f, 8.1739f, 9.4695f, 10.6632f, 10.8699f, 11.6769f, 12.7893f, 12.2871f, 1.788f, 2.2969f, // 55 | DURATION_MAINACT: 3
    0.0f, 0.0927f, -0.0665f, -0.3709f, -0.1459f, 1.1746f, 9.1501f, 9.786f, 11.5072f, 11.9124f, 11.8672f, 12.9015f, 14.2958f, 14.6231f, 13.2125f, // 56 | DURATION_MAINACT: 4
    0.0f, 0.4373f, 0.4777f, 0.7061f, 1.0749f, 2.3931f, 10.0075f, 10.9398f, 12.1185f, 12.7659f, 13.008f, 13.026f, 14.7263f, 14.9938f, 16.1188f, // 57 | DURATION_MAINACT: 5
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f // 58 | DURATION_MAINACT: 6
};


inline constexpr auto MinorActivityDurationUtilitySimdWeights = fastchoice::pad_weights<16, 15>(MinorActivityDurationUtilityPackedWeights);

template<bool Padded>
struct MinorActivityDurationUtilityImpl {
    static constexpr std::size_t alternative_count = 15;
    static constexpr std::size_t padded_alternative_count = 16;
    static constexpr std::size_t row_count = 59;
    static constexpr std::size_t category_count = 10;
    static constexpr std::size_t stride = Padded ? padded_alternative_count : alternative_count;
    static constexpr std::size_t output_size = stride;

    static constexpr std::size_t BASE_OFFSET = 0;
    static constexpr std::size_t BASE_ROWS = 1;
    static constexpr std::size_t DAY_OFFSET = 1;
    static constexpr std::size_t DAY_ROWS = 7;
    static constexpr std::size_t ACTIVITY_TYPE_OFFSET = 8;
    static constexpr std::size_t ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_OFFSET = 14;
    static constexpr std::size_t TOUR_ACTIVITY_TYPE_ROWS = 6;
    static constexpr std::size_t TOUR_POSITION_OFFSET = 20;
    static constexpr std::size_t TOUR_POSITION_ROWS = 3;
    static constexpr std::size_t ACTIVITY_BEFORE_MAIN_OFFSET = 23;
    static constexpr std::size_t ACTIVITY_BEFORE_MAIN_ROWS = 2;
    static constexpr std::size_t ACTS_IN_TOUR_OFFSET = 25;
    static constexpr std::size_t ACTS_IN_TOUR_ROWS = 5;
    static constexpr std::size_t NUM_ACTS_IN_DAY_OFFSET = 30;
    static constexpr std::size_t NUM_ACTS_IN_DAY_ROWS = 7;
    static constexpr std::size_t NUM_TOURS_IN_DAY_OFFSET = 37;
    static constexpr std::size_t NUM_TOURS_IN_DAY_ROWS = 4;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_OFFSET = 41;
    static constexpr std::size_t AVERAGE_TIME_PER_ACTIVITY_ROWS = 11;
    static constexpr std::size_t DURATION_MAINACT_OFFSET = 52;
    static constexpr std::size_t DURATION_MAINACT_ROWS = 7;
    const float* __restrict weights =
        Padded ? MinorActivityDurationUtilitySimdWeights.data() : MinorActivityDurationUtilityPackedWeights.data();

    void utilities(
        float* __restrict out,
        const mobility::MobilityWeek &mobilityWeek,
        std::size_t dayIndex,
        mobility::Index tourIndex,
        mobility::Index activityIndex,
        const mobility::TimeBudgets &budgets
    ) const {
        const auto dayCategoryIndex = static_cast<std::size_t>(dayIndex);
        assert(dayCategoryIndex < DAY_ROWS);
        const auto dayRow = DAY_OFFSET + dayCategoryIndex;

        const auto activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.activities[activityIndex].type);
        assert(activity_typeCategoryIndex < ACTIVITY_TYPE_ROWS);
        const auto activity_typeRow = ACTIVITY_TYPE_OFFSET + activity_typeCategoryIndex;

        const auto tour_activity_typeCategoryIndex = static_cast<std::size_t>(mobilityWeek.tours[tourIndex].purpose);
        assert(tour_activity_typeCategoryIndex < TOUR_ACTIVITY_TYPE_ROWS);
        const auto tour_activity_typeRow = TOUR_ACTIVITY_TYPE_OFFSET + tour_activity_typeCategoryIndex;

        const auto tour_positionCategoryIndex = static_cast<std::size_t>((tourIndex < mobilityWeek.days[dayIndex].main_tour ? 0u :
        tourIndex > mobilityWeek.days[dayIndex].main_tour ? 2u : 1u));
        assert(tour_positionCategoryIndex < TOUR_POSITION_ROWS);
        const auto tour_positionRow = TOUR_POSITION_OFFSET + tour_positionCategoryIndex;

        const auto activity_before_mainCategoryIndex = activityIndex < mobilityWeek.tours[tourIndex].main_activity;
        assert(activity_before_mainCategoryIndex < ACTIVITY_BEFORE_MAIN_ROWS);
        const auto activity_before_mainRow = ACTIVITY_BEFORE_MAIN_OFFSET + activity_before_mainCategoryIndex;

        const auto acts_in_tourCategoryIndex = static_cast<std::size_t>(([](auto n) {
    return n >= 1 && n <= 4 ? n - 1 : 4u;
})(mobilityWeek.tours[tourIndex].activityCount()));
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

        const auto duration_mainactCategoryIndex =
            static_cast<std::size_t>(
                mobilityWeek.durationOfMainActivities(dayIndex)
            );
        assert(duration_mainactCategoryIndex < DURATION_MAINACT_ROWS);
        const auto duration_mainactRow = DURATION_MAINACT_OFFSET + duration_mainactCategoryIndex;


        for (std::size_t a = 0; a < stride; ++a) {
            out[a] =
                  weights[BASE_OFFSET * stride + a]
                + weights[dayRow * stride + a]
                + weights[activity_typeRow * stride + a]
                + weights[tour_activity_typeRow * stride + a]
                + weights[tour_positionRow * stride + a]
                + weights[activity_before_mainRow * stride + a]
                + weights[acts_in_tourRow * stride + a]
                + weights[num_acts_in_dayRow * stride + a]
                + weights[num_tours_in_dayRow * stride + a]
                + weights[average_time_per_activityRow * stride + a]
                + weights[duration_mainactRow * stride + a];
        }
    }
};

using MinorActivityDurationUtility = MinorActivityDurationUtilityImpl<fastchoice::simd_padding>;
