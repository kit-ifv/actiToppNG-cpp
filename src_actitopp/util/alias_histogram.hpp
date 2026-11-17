//
// Created by fi7528 on 05.11.2026.
//

#ifndef FASTCHOICEMODEL_ALIAS_HISTOGRAM_HPP
#define FASTCHOICEMODEL_ALIAS_HISTOGRAM_HPP
#include <cstdint>
#include <array>
#include <numeric>
#include <random>
#include <span>


template<class T>
struct AliasHistogram {
    std::span<const T> elements;
    std::span<const float> biased_coins;
    std::span<const std::uint16_t> aliases;

    template<class RNG>
    int sample(RNG& rng) const {
        std::uniform_int_distribution<std::size_t> columnDist(
            0, elements.size() - 1
        );
        std::uniform_real_distribution<float> coinDist(0.0f, 1.0f);

        const auto column = columnDist(rng);
        const auto selected =
            coinDist(rng) < biased_coins[column]
                ? column
                : aliases[column];

        return static_cast<int>(elements[selected]);
    }
    [[nodiscard]]
    constexpr bool contains(const T& target) const noexcept {
        return !elements.empty()
            && target >= elements.front()
            && target <= elements.back();
    }

    template<class RNG>
    int sample(RNG& rng, int lower, int upper) const {
        // Check whether at least one element is eligible.
        const auto first = std::lower_bound(
            elements.begin(), elements.end(), lower
        );

        if (first == elements.end() || *first > upper)
            throw std::out_of_range("No eligible histogram element");

        // Exact conditional sampling by rejection.
        int result;
        do {
            result = sample(rng);
        } while (result < lower || result > upper);

        return result;
    }
    [[nodiscard]]
    double probability_at(const std::size_t index) const {
        if (index >= elements.size())
            throw std::out_of_range("Histogram index out of range");

        const auto n = elements.size();

        double mass = biased_coins[index];

        for (std::size_t i = 0; i < n; ++i) {
            if (aliases[i] == index) {
                mass += 1.0 - biased_coins[i];
            }
        }

        return mass / static_cast<double>(n);
    }
    [[nodiscard]]
    double probability(const int element) const {
        // Requires elements sorted in ascending order.
        const auto it = std::ranges::lower_bound(elements, element);

        if (it == elements.end() || *it != element)
            return 0.0;

        return probability_at(
            static_cast<std::size_t>(it - elements.begin())
        );
    }
};

template<std::size_t N, class T>
struct AliasStorage {
    std::array<T, N> elements;
    std::array<float, N> biased_coins;
    std::array<std::uint16_t, N> aliases;

    constexpr auto view(std::size_t begin, std::size_t end) const {
        return AliasHistogram{
            std::span{elements}.subspan(begin, end - begin),
            std::span{biased_coins}.subspan(begin, end - begin),
            std::span{aliases}.subspan(begin, end - begin)
        };
    }
};
template<std::size_t N, std::size_t H, class T>
struct AliasHistogramTable {
    AliasStorage<N, T> storage;

    // Exclusive end index of each histogram.
    std::array<std::size_t, H> ends;

    constexpr AliasHistogram<T> operator[](std::size_t index) const {
        const auto begin = index == 0 ? 0 : ends[index - 1];
        const auto end = ends[index];

        return storage.view(begin, end);
    }

    static constexpr std::size_t size() {
        return H;
    }
    [[nodiscard]]
    std::size_t lower_bound(const T& target) const {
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
    std::size_t upper_bound(const T& target) const {
        for (std::size_t i = H; i > 1; --i) {
            if (storage.elements[ends[i - 2] - 1] < target)
                return i - 1;
        }
        return 0;
    }
};
struct AliasOutput {
    std::span<float> coins;
    std::span<std::uint16_t> aliases;
};

struct AliasWorkspace {
    std::span<double> scaled;
    std::span<std::size_t> small;
    std::span<std::size_t> large;
};

constexpr void make_alias_histogram(
    std::span<const int> counts,
    AliasOutput out,
    AliasWorkspace work
) {
    const std::size_t n = counts.size();
    auto scaled = work.scaled;
    auto small = work.small;
    auto large = work.large;
    auto biased_coins = out.coins;
    auto aliases = out.aliases;
    if (n == 0)
        throw "Empty histogram";

    const auto total = std::accumulate(
        counts.begin(), counts.end(), std::int64_t{0}
    );

    if (total <= 0)
        throw "Invalid histogram total";

    std::size_t smallCount = 0;
    std::size_t largeCount = 0;

    for (std::size_t i = 0; i < n; ++i) {
        if (counts[i] <= 0)
            throw "Counts must be positive";

        scaled[i] = static_cast<double>(counts[i]) * n / total;

        aliases[i] = static_cast<std::uint16_t>(i);

        if (scaled[i] < 1.0)
            small[smallCount++] = i;
        else
            large[largeCount++] = i;
    }

    while (smallCount > 0 && largeCount > 0) {
        const auto s = small[--smallCount];
        const auto l = large[--largeCount];

        biased_coins[s] = static_cast<float>(scaled[s]);
        aliases[s] = static_cast<std::uint16_t>(l);

        scaled[l] += scaled[s] - 1.0;

        if (scaled[l] < 1.0)
            small[smallCount++] = l;
        else
            large[largeCount++] = l;
    }

    while (smallCount > 0) {
        biased_coins[small[--smallCount]] = 1.0f;
    }

    while (largeCount > 0) {
        biased_coins[large[--largeCount]] = 1.0f;
    }
}
template<std::size_t N>
struct AliasData {
    std::array<float, N> coins;
    std::array<std::uint16_t, N> aliases;
};
template<std::size_t N>
consteval AliasData<N> make_alias_histogram(
    const std::array<int, N>& counts
) {
    AliasData<N> result{};

    std::array<double, N> scaled{};
    std::array<std::size_t, N> small{};
    std::array<std::size_t, N> large{};

    make_alias_histogram(
        std::span<const int>{counts},
        AliasOutput{
            std::span{result.coins},
            std::span{result.aliases}
        },
        AliasWorkspace{
            std::span{scaled},
            std::span{small},
            std::span{large}
        }
    );

    return result;
}

template<std::size_t N, class T, std::integral... Offsets>
consteval auto make_alias_histogram_table(
    const std::array<T, N>& elements,
    const std::array<int, N>& counts,
    Offsets... offsets
) {
    constexpr std::size_t H = sizeof...(Offsets) + 1;

    static_assert(N > 0);
    static_assert(N <= std::numeric_limits<std::uint16_t>::max());

    // Boundaries needed only during construction.
    std::array<std::size_t, H + 1> boundaries{
        0, static_cast<std::size_t>(offsets)..., N
    };

    AliasHistogramTable<N, H, T> table{};

    // Workspace: discarded after constant evaluation.
    std::array<double, N> scaled{};
    std::array<std::size_t, N> small{};
    std::array<std::size_t, N> large{};

    for (std::size_t h = 0; h < H; ++h) {
        const auto first = boundaries[h];
        const auto last = boundaries[h + 1];

        if (first >= last || last > N)
            throw "Invalid histogram boundaries";

        const auto size = last - first;

        // Keep absolute element values.
        for (std::size_t j = first; j < last; ++j) {
            if (j > first && elements[j] <= elements[j - 1])
                throw "Histogram elements must be strictly increasing";

            table.storage.elements[j] = elements[j];
        }

        // Reuse the single-histogram alias construction.
        make_alias_histogram(
            std::span{counts}.subspan(first, size),
            AliasOutput{
                std::span{table.storage.biased_coins}.subspan(first, size),
                std::span{table.storage.aliases}.subspan(first, size)
            },
            AliasWorkspace{
                std::span{scaled}.first(size),
                std::span{small}.first(size),
                std::span{large}.first(size)
            }
        );

        table.ends[h] = last;
    }

    return table;
}
#endif