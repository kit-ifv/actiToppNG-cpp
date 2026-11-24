//
// Created by fi7528 on 03.11.2026.
//

#include <random>
#include <gtest/gtest.h>

#include "activity_plan.hpp"
#include "week_routine.hpp"
#include "enums/AgeCategory.hpp"
#include "histogram_sources/educationBudgetHistograms.hpp"
#include "histogram_sources/majorActivityDurationHistograms.hpp"
#include "histogram_sources/minorActivityDurationHistograms.hpp"
#include "histogram_sources/transportBudgetHistograms.hpp"
#include "histogram_sources/workBudgetHistograms.hpp"
#include "util/alias_histogram.hpp"
#include "util/histogram.hpp"
#include "util/sparse_histogram.hpp"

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
    constexpr auto histogram = make_alias_histogram(
        std::array{1, 2, 3, 4}
    );

    static_assert(histogram.coins.size() == 4);
    static_assert(histogram.aliases.size() == 4);

    for (float probability: histogram.coins) {
        EXPECT_GE(probability, 0.0f);
        EXPECT_LE(probability, 1.0f);
    }

    for (std::uint32_t alias: histogram.aliases) {
        EXPECT_LT(alias, 4u);
    }
}

TEST(HistogramCreation, AliasTableFromIntegerCounts) {
    static constexpr auto table = make_alias_histogram_table(
        std::array{1, 2, 4, 5, 8},
        std::array{1, 2, 3, 4, 5},
        2
    );

    static_assert(table.size() == 2);
    static_assert(table.ends == std::array<std::size_t, 2>{2, 5});

    static_assert(table[0].elements[0] == 1);
    static_assert(table[1].elements[0] == 4);
    static_assert(table[1].elements[2] == 8);
    EXPECT_EQ(table.upper_bound(1000), 1);
    std::mt19937 rng{12345};

    for (int i = 0; i < 1000; ++i) {
        const int result = table[1].sample(rng);

        EXPECT_TRUE(result == 4 || result == 5 || result == 8);
    }

    const auto histogram = table[1];

    // Second histogram: weights 3, 4, 5, total 12.
    EXPECT_NEAR(histogram.probability(4), 3.0 / 12.0, 1e-6);
    EXPECT_NEAR(histogram.probability(5), 4.0 / 12.0, 1e-6);
    EXPECT_NEAR(histogram.probability(8), 5.0 / 12.0, 1e-6);

    EXPECT_DOUBLE_EQ(histogram.probability(6), 0.0);
    EXPECT_DOUBLE_EQ(histogram.probability(100), 0.0);
}


TEST(HistogramCreation, SparseCumulativeTable) {
    static constexpr auto table = make_sparse_histogram_table(
        std::array{1, 2, 4, 5, 8},
        std::array{1, 2, 3, 4, 5},
        2
    );

    static_assert(table.size() == 2);
    static_assert(table.ends[0] == 2);
    static_assert(table.ends[1] == 5);

    // Histogram 1 has counts {3, 4, 5}.
    static_assert(table.storage.cdf[2] == 0.25f);
    static_assert(table.storage.cdf[4] == 1.0f);

    std::mt19937 rng{12345};

    const auto histogram = table[1];

    EXPECT_NEAR(histogram.probability(4), 3.0 / 12.0, 1e-6);
    EXPECT_NEAR(histogram.probability(5), 4.0 / 12.0, 1e-6);
    EXPECT_NEAR(histogram.probability(8), 5.0 / 12.0, 1e-6);
    EXPECT_DOUBLE_EQ(histogram.probability(6), 0.0);

    for (int i = 0; i < 1000; ++i) {
        const auto result = histogram.sample(rng, 5, 8);
        EXPECT_TRUE(result == 5 || result == 8);
    }

    // Exact bounds around a single available element.
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(histogram.sample(rng, 6, 8), 8);
    }

    // The interval contains no nonzero-count elements.
    EXPECT_THROW(
        histogram.sample(rng, 6, 7),
        std::out_of_range
    );
}



TEST(HistogramCreation, DenseMatchesSparse) {
    static constexpr std::array<int, 8> example_elements{
        1, 3, 5, 10, 15, 20, 21, 24
    };

    static constexpr std::array<int, 8> example_counts{
        10, 20, 30, 5, 15, 3, 4, 5
    };
    static constexpr auto exampleAlias =
    make_alias_histogram_table(
        example_elements,
        example_counts,
        3, 5
    );

    static constexpr auto exampleSparseCumulative =
        make_sparse_histogram_table(
            example_elements,
            example_counts,
            3, 5
        );

    static constexpr auto exampleDenseCumulative =
        make_cumulative_histogram_table<16>(
            example_elements,
            example_counts,
            3, 5
        );
    static_assert(exampleDenseCumulative.size() == 3);
    static_assert(exampleDenseCumulative.cdf.size() == 16);

    // The three dense histograms occupy:
    // [0, 5), [5, 11), [11, 16)
    static_assert(exampleDenseCumulative.ends[0] == 5);
    static_assert(exampleDenseCumulative.ends[1] == 11);
    static_assert(exampleDenseCumulative.ends[2] == 16);

    std::mt19937 rng{12345};

    auto dense = exampleDenseCumulative[0];
    auto sparse = exampleSparseCumulative[0];

    EXPECT_NEAR(dense.probability(3), 20.0 / 60.0, 1e-6);
    EXPECT_NEAR(sparse.probability(3), 20.0 / 60.0, 1e-6);
}

TEST(WorkHistograms, AreIdentical) {
    static_assert(
    workBudgetHistogramsDenseCumulative.starts.back() +
    workBudgetHistogramsDenseCumulative.ends.back() -
    (workBudgetHistogramsDenseCumulative.size() == 1
        ? 0
        : workBudgetHistogramsDenseCumulative.ends[
            workBudgetHistogramsDenseCumulative.size() - 2
        ]) - 1
    == workBudgetHistograms_elements.back()
);
}

TEST(TransportHisgorams, Works) {
    const auto x = transportBudgetHistograms;
    const auto y = educationBudgetHistograms;
    std::mt19937 rng{12345};
    EXPECT_EQ(86, x[1].sample(rng));
    EXPECT_EQ(1086, y[1].sample(rng));

}

TEST(AliasHistogram, Properlowerbound) {
    static constexpr std::array<int, 8> example_elements{
        1, 3, 5, 10, 15, 20, 21, 24
    };

    static constexpr std::array<int, 8> example_counts{
        10, 20, 30, 5, 15, 3, 4, 5
    };
    static constexpr auto exampleAlias =
    make_alias_histogram_table(
        example_elements,
        example_counts,
        3, 5
    );
    constexpr auto x = exampleAlias[0];
    constexpr auto x2 = exampleAlias[1];




    EXPECT_EQ(15, x2.elements.back());

    EXPECT_EQ(1, x.elements.front());
    EXPECT_EQ(5, x.elements.back());

    EXPECT_EQ(true, x.contains(2));
    EXPECT_EQ(false, x.contains(6));
    EXPECT_EQ(0, exampleAlias.lower_bound(5));
    EXPECT_EQ(1, exampleAlias.lower_bound(6));

    EXPECT_EQ(2, exampleAlias.upper_bound(20));
    EXPECT_EQ(0, exampleAlias.upper_bound(3));
    EXPECT_EQ(1, exampleAlias.upper_bound(15));
    EXPECT_EQ(2, exampleAlias.upper_bound(16));

}

TEST(AliasHistogram, DoesNotMissample) {
    std::mt19937 rng{12345};
    static constexpr std::array<int, 8> example_elements{
        1, 2,3,4,5,6,7,8,
    };

    static constexpr std::array<int, 8> example_counts{
        10, 20, 1, 5, 15, 30, 4, 5
    };
    static constexpr auto exampleAlias =
    make_alias_histogram_table(
        example_elements,
        example_counts,
        7
    );
    const auto x = exampleAlias[0];
    for (int i =0; i < 100; ++i) {
        auto result = x.sample(rng, 3, 4);
        EXPECT_TRUE(result == 3 || result ==4);
    }

}