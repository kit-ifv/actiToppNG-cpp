//
// Created by fi7528 on 03.11.2026.
//

#include <random>
#include <gtest/gtest.h>

#include "util/histogram.hpp"

// A mock RNG for testing
class MockRNG {
public:

    using result_type = unsigned int;
    result_type value = 50;

    // Must provide min() and max() so std::uniform_real_distribution knows the scale
    static constexpr result_type min() { return 0; }
    static constexpr result_type max() { return 100; }

    // operator() returns the raw integer value
    result_type operator()() {
        // If max() is 100, returning 50 will cause
        // std::uniform_real_distribution to yield exactly 0.5!
        return value;
    }
};
TEST(HistogramCreation, FromIntegerCounts) {
    constexpr std::array<int, 5> hello{1, 1, 1, 1, 1};

    // std::mt19937 rnd{12345};
    MockRNG rnd{50};
    constexpr auto histogram = make_cumulative_histogram(hello, 2);
    auto x = histogram[1];
    auto result = x.sample(rnd);
    std::cout << result << std::endl;
    ASSERT_EQ(1, result);
    static_assert(histogram.info.size() == 2);
    static_assert(histogram.storage.cdf[1] == 1.0f);
    static_assert(histogram.storage.cdf[4] == 1.0f);
}

TEST(HistogramCreation, Aliasing) {

}