//
// Created by fi7528 on 05.11.2026.
//

#ifndef FASTCHOICEMODEL_CUMULATIVE_HISTOGRAM_HPP
#define FASTCHOICEMODEL_CUMULATIVE_HISTOGRAM_HPP

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <random>
#include <span>
#include <stdexcept>
#include <type_traits>

template<std::integral T>
struct CumulativeHistogram {
    T first_element;
    std::span<const float> cdf;

    template<class RNG>
    T sample(RNG &rng) const {
        const auto last = static_cast<T>(
            static_cast<std::int64_t>(first_element) +
            static_cast<std::int64_t>(cdf.size()) - 1
        );

        return sample(rng, first_element, last);
    }

    template<class RNG>
    T sample(RNG &rng, T lower, T upper) const {
        if (lower > upper)
            throw std::out_of_range("Invalid histogram bounds");

        const auto first_value =
                static_cast<std::int64_t>(first_element);

        const auto last_value =
                first_value + static_cast<std::int64_t>(cdf.size()) - 1;

        const auto lo = std::max<std::int64_t>(
            lower, first_value
        );

        const auto hi = std::min<std::int64_t>(
            upper, last_value
        );

        if (lo > hi)
            throw std::out_of_range("No elements within bounds");

        const auto first =
                static_cast<std::size_t>(lo - first_value);

        const auto last =
                static_cast<std::size_t>(hi - first_value) + 1;

        const float lower_mass =
                first == 0 ? 0.0f : cdf[first - 1];

        const float upper_mass = cdf[last - 1];

        if (lower_mass >= upper_mass)
            throw std::out_of_range("No probability mass within bounds");

        std::uniform_real_distribution<float> dist(
            lower_mass, upper_mass
        );

        const float target = dist(rng);

        const auto it = std::upper_bound(
            cdf.begin() + first,
            cdf.begin() + last,
            target
        );

        const auto index = it == cdf.begin() + last
                               ? last - 1
                               : static_cast<std::size_t>(it - cdf.begin());

        return static_cast<T>(
            first_value + static_cast<std::int64_t>(index)
        );
    }

    [[nodiscard]]
    double probability(T element) const {
        const auto index =
                static_cast<std::int64_t>(element) -
                static_cast<std::int64_t>(first_element);

        if (index < 0 ||
            static_cast<std::uint64_t>(index) >= cdf.size()) {
            return 0.0;
        }

        const auto i = static_cast<std::size_t>(index);

        return static_cast<double>(cdf[i]) -
               (i == 0 ? 0.0 : static_cast<double>(cdf[i - 1]));
    }
};

template<std::size_t N, std::size_t H, std::integral T>
struct CumulativeHistogramTable {
    std::array<float, N> cdf;

    // Dense histograms need their first actual element value.
    std::array<T, H> starts;

    // Exclusive end positions in the flattened CDF.
    std::array<std::size_t, H> ends;
    // Dense elements derived from starts and ends.
    constexpr auto operator[](std::size_t index) const {
        const auto begin = index == 0 ? 0 : ends[index - 1];
        const auto end = ends[index];

        return CumulativeHistogram<T>{
            starts[index],
            std::span{cdf}.subspan(begin, end - begin)
        };
    }

    constexpr std::size_t size() const {
        return H;
    }

    [[nodiscard]]
std::size_t lower_bound(const T &target) const {
        for (std::size_t i = 0; i < H; ++i) {
            if (ends[i] - 1 >= target)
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
            if (ends[i - 2] - 1 < target)
                return i - 1;
        }
        return 0;
    }
};

template<
    std::size_t DenseSize,
    std::size_t N,
    std::integral T,
    std::integral... Offsets
>
consteval auto make_cumulative_histogram_table(
    const std::array<T, N> &elements,
    const std::array<int, N> &counts,
    Offsets... offsets
) {
    constexpr std::size_t H = sizeof...(Offsets) + 1;

    static_assert(N > 0);
    static_assert(DenseSize > 0);

    std::array<std::size_t, H + 1> boundaries{
        0, static_cast<std::size_t>(offsets)..., N
    };

    CumulativeHistogramTable<DenseSize, H, T> table{};

    std::size_t destination = 0;

    for (std::size_t h = 0; h < H; ++h) {
        const auto first = boundaries[h];
        const auto last = boundaries[h + 1];

        if (first >= last || last > N)
            throw "Invalid histogram boundaries";

        table.starts[h] = elements[first];

        std::int64_t total = 0;

        for (std::size_t j = first; j < last; ++j) {
            if (counts[j] <= 0)
                throw "Counts must be positive";

            if (j > first && elements[j] <= elements[j - 1])
                throw "Elements must be strictly increasing";

            total += counts[j];
        }

        const auto min_element =
                static_cast<std::int64_t>(elements[first]);

        const auto max_element =
                static_cast<std::int64_t>(elements[last - 1]);

        const auto width =
                static_cast<std::uint64_t>(
                    max_element - min_element + 1
                );

        if (width > DenseSize - destination)
            throw "DenseSize is too small";

        std::int64_t cumulative = 0;
        std::size_t source = first;

        for (std::size_t j = 0;
             j < static_cast<std::size_t>(width);
             ++j) {
            const auto element =
                    min_element + static_cast<std::int64_t>(j);

            if (source < last &&
                static_cast<std::int64_t>(elements[source]) == element) {
                cumulative += counts[source++];
            }

            table.cdf[destination++] = static_cast<float>(
                static_cast<double>(cumulative) /
                static_cast<double>(total)
            );
        }

        table.cdf[destination - 1] = 1.0f;
        table.ends[h] = destination;
    }

    if (destination != DenseSize)
        throw "DenseSize does not match histogram data";

    return table;
}

#endif // FASTCHOICEMODEL_CUMULATIVE_HISTOGRAM_HPP
