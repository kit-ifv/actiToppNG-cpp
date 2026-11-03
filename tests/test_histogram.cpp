//
// Created by fi7528 on 03.11.2026.
//

#include <random>
#include <gtest/gtest.h>

#include "util/histogram.hpp"


TEST(HistogramCreation, FromIntegerCounts) {
    constexpr std::array<int, 5> hello{1, 1, 1, 1, 1};

    std::mt19937 rnd{12345};
    constexpr auto histogram = make_cumulative_histogram(hello, 2);
    auto x = histogram[1];
    auto result = x.sample(rnd);
    ASSERT_EQ(-1, result);
    static_assert(histogram.info.size() == 2);
    static_assert(histogram.storage.cdf[1] == 1.0f);
    static_assert(histogram.storage.cdf[4] == 1.0f);
}