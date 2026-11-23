//
// Created by fi7528 on 05.11.2026.
//

#ifndef FASTCHOICEMODEL_SPARSE_HISTOGRAM_HPP
#define FASTCHOICEMODEL_SPARSE_HISTOGRAM_HPP
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <span>
#include <stdexcept>

template<class T>
struct SparseCumulativeHistogram {
    std::span<const T> elements;
    std::span<const float> cdf;

private:
    template<class RNG>
    T sample_range(
        RNG &rng,
        std::size_t first,
        std::size_t last
    ) const {
        if (first >= last)
            throw std::out_of_range("Empty histogram range");

        const double lower_mass =
                first == 0 ? 0.0 : cdf[first - 1];

        const double upper_mass = cdf[last - 1];

        if (lower_mass >= upper_mass)
            throw std::out_of_range("No probability mass in range");

        std::uniform_real_distribution<double> dist(0.0, 1.0);

        const double p =
                lower_mass + dist(rng) * (upper_mass - lower_mass);

        const auto begin = cdf.begin() + first;
        const auto end = cdf.begin() + last;

        const auto it = std::upper_bound(begin, end, p);

        // Protect against rounding to the upper boundary.
        const std::size_t index = it == end
                                      ? last - 1
                                      : static_cast<std::size_t>(it - cdf.begin());

        return elements[index];
    }

public:
    template<class RNG>
    T sample(RNG &rng) const {
        return sample_range(rng, 0, elements.size());
    }

    template<class RNG>
    T sample(RNG &rng, const T &lower, const T &upper) const {
        const auto first = std::lower_bound(
            elements.begin(), elements.end(), lower
        );

        const auto last = std::upper_bound(
            first, elements.end(), upper
        );
        if (first == last) {
            return std::uniform_int_distribution<T>(lower, upper)(rng);
        }
        return sample_range(
            rng,
            static_cast<std::size_t>(first - elements.begin()),
            static_cast<std::size_t>(last - elements.begin())
        );
    }

    [[nodiscard]]
    double probability_at(std::size_t index) const {
        if (index >= cdf.size())
            throw std::out_of_range("Histogram index out of range");

        const double previous =
                index == 0 ? 0.0 : cdf[index - 1];

        return static_cast<double>(cdf[index]) - previous;
    }

    [[nodiscard]]
    double probability(const T &element) const {
        const auto it = std::lower_bound(
            elements.begin(), elements.end(), element
        );

        if (it == elements.end() || *it != element)
            return 0.0;

        return probability_at(
            static_cast<std::size_t>(it - elements.begin())
        );
    }
};

template<std::size_t N, class T>
struct SparseCumulativeStorage {
    std::array<T, N> elements;
    std::array<float, N> cdf;

    constexpr auto view(
        std::size_t begin,
        std::size_t end
    ) const {
        return SparseCumulativeHistogram<T>{
            std::span{elements}.subspan(begin, end - begin),
            std::span{cdf}.subspan(begin, end - begin)
        };
    }
};

template<std::size_t N, std::size_t H, class T>
struct SparseCumulativeHistogramTable {
    SparseCumulativeStorage<N, T> storage;
    std::array<std::size_t, H> ends;

    constexpr auto operator[](std::size_t index) const {
        const auto begin = index == 0 ? 0 : ends[index - 1];
        const auto end = ends[index];

        return storage.view(begin, end);
    }

    [[nodiscard]] constexpr std::size_t size() const {
        return H;
    }

    constexpr std::size_t lowestValidIndex(T lower) const {
        std::size_t i = 0;

        while (i < H && storage.elements[ends[i] - 1] < lower)
            ++i;

        return i;
    }

    constexpr std::size_t highestValidIndex(T upper) const {
        std::size_t i = H;

        while (i > 0) {
            const auto begin = i == 1 ? 0 : ends[i - 2];

            if (storage.elements[begin] <= upper)
                break;

            --i;
        }

        return i;
    }

    [[nodiscard]]
    std::size_t lower_bound(const T &target) const {
        for (std::size_t i = 0; i < H; ++i) {
            if (storage.elements[ends[i] - 1] >= target)
                return i;
        }
        return H;
    }

    /**
     * Return the index of the first histogram from the top which could feasibly contain the target as an element.
     * Meaning that the lower bound of the histogram is smaller than the target. The lower bound of the histogram is
     * defined by the end index minus one, which is the last element of the histogram before. All elements larger than
     * the end point of the histogram before are considered valid elements of the current histogram, Thus if the target
     * is greater than the end point of the histogram before, then it is the first histogram that can fulifill the upper
     * bound -> And consequently all lower histograms also fulfill the upper bound.
     *
     * Remember this method is only to determine theoretical feasibility. And we can only assume infeasibility if the
     * target provably lies outside the histogram.
     * @param target
     * @return
     */
    [[nodiscard]]
    std::size_t upper_bound(const T &target) const {
        for (std::size_t i = H; i > 1; --i) {
            if (storage.elements[ends[i - 2] - 1] < target)
                return i - 1;
        }
        return 0;
    }
};

// Constructs the CDF for a single histogram.
constexpr void make_sparse_histogram(
    std::span<const int> counts,
    std::span<float> cdf
) {
    if (counts.empty() || counts.size() != cdf.size())
        throw "Invalid histogram sizes";

    const auto total = std::accumulate(
        counts.begin(),
        counts.end(),
        std::int64_t{0}
    );

    if (total <= 0)
        throw "Histogram must have positive total weight";

    std::int64_t cumulative = 0;

    for (std::size_t i = 0; i < counts.size(); ++i) {
        if (counts[i] <= 0)
            throw "Sparse histogram counts must be positive";

        cumulative += counts[i];

        cdf[i] = static_cast<float>(
            static_cast<double>(cumulative) /
            static_cast<double>(total)
        );
    }

    // Guarantee that the last CDF entry is exactly 1.
    cdf.back() = 1.0f;
}

template<std::size_t N, class T, std::integral... Offsets>
consteval auto make_sparse_histogram_table(
    const std::array<T, N> &elements,
    const std::array<int, N> &counts,
    Offsets... offsets
) {
    constexpr std::size_t H = sizeof...(Offsets) + 1;

    static_assert(N > 0);

    std::array<std::size_t, H + 1> boundaries{
        0, static_cast<std::size_t>(offsets)..., N
    };

    SparseCumulativeHistogramTable<N, H, T> table{};

    for (std::size_t h = 0; h < H; ++h) {
        const auto first = boundaries[h];
        const auto last = boundaries[h + 1];

        if (first >= last || last > N)
            throw "Invalid histogram boundaries";

        const auto size = last - first;

        for (std::size_t j = first; j < last; ++j) {
            if (j > first && !(elements[j - 1] < elements[j]))
                throw "Histogram elements must be strictly increasing";

            table.storage.elements[j] = elements[j];
        }

        // Delegate to the single-histogram constructor.
        make_sparse_histogram(
            std::span{counts}.subspan(first, size),
            std::span{table.storage.cdf}.subspan(first, size)
        );

        table.ends[h] = last;
    }

    return table;
}

#endif // FASTCHOICEMODEL_SPARSE_HISTOGRAM_HPP
