//
// Created by fi7528 on 03.11.2026.
//

#ifndef FASTCHOICEMODEL_HISTOGRAM_HPP
#define FASTCHOICEMODEL_HISTOGRAM_HPP
#include <cstdint>
#include <array>
#include <numeric>
#include <span>
template<class H, class RNG>
concept Histogram = requires(
    const H &histogram,
    RNG &rng,
    int lower,
    int upper
)
        {
            { histogram.sample(rng, lower, upper) } -> std::same_as<int>;
            { histogram.sample(rng) } -> std::same_as<int>;
        };

struct HistogramInfo {
    int offset; // First value represented by histogram
    std::uint32_t begin; // Index in flattened CDF
    std::uint32_t end; // One past the last index
};

template<class H>
struct HistogramView {
    int offset;
    H histogram;

    template<class RNG>
    int sample(RNG &rng, const int lower, int upper) const {
        return histogram.sample(rng, lower - offset, upper - offset)
               + offset;
    }

    template<class RNG>
    int sample(RNG &rng) const {
        return histogram.sample(rng);
    }
};


template<class Storage, std::size_t H>
struct HistogramTable {
    Storage storage;
    std::array<HistogramInfo, H> info;

    constexpr auto operator[](std::size_t index) const {
        const auto &h = info[index];

        return HistogramView{
            h.offset,
            storage.view(h.begin, h.end)
        };
    }
};
struct SparseCumulativeHistogram {
    std::span<const float> cdf;
    std::span<const std::uint16_t> indices;
};

template<std::size_t N>
struct SparseCumulativeStorage {
    std::array<float, N> cdf;
    std::array<std::uint16_t, N> indices;

    constexpr auto view(
        const std::size_t begin,
        const std::size_t end
    ) const {
        return SparseCumulativeHistogram{
            std::span{cdf}.subspan(begin, end - begin),
            std::span{indices}.subspan(begin, end - begin)
        };
    }
};
struct CumulativeHistogram {
    std::span<const float> cdf;

    template<class RNG>
    int sample(RNG &rng, int lower, int upper) const {
        return -1;
    }

    template<class RNG>
    int sample(RNG &rng) const {
        std::uniform_real_distribution<float> dist(0.0, 1.0);
        auto random_number = dist (rng);
        // auto it = std::ranges::find_if(cdf, [random_number](float x) {
        //     return x > random_number;
        // });
        auto it = std::ranges::lower_bound(cdf, random_number);
        // Handle edge case where random_number is larger than all elements
        if (it == cdf.end()) {
            return static_cast<int>(cdf.size() - 1);
        }

        // Convert the iterator to an integer index using distance
        return static_cast<int>(std::ranges::distance(cdf.begin(), it));
    }
};

struct AliasHistogram {
    int offset;
    std::span<const float> probabilities;
    std::span<const std::uint32_t> aliases;

    template<class RNG>
    int sample(RNG &rng, int lower, int upper) const {
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist(rng);
    }

    template<class RNG>
    int sample(RNG &rng) const {
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist (rng);
    }
};


template<std::size_t N>
struct AliasStorage {
    std::array<int, N> elements;
    std::array<float, N> biased_coins;
    std::array<int, N> aliases;


    constexpr auto view(size_t begin, size_t end) const {
        return AliasHistogram{

        };
    }
};
template<std::size_t N>
struct CumulativeStorage {
    std::array<float, N> cdf;

    constexpr auto view(std::size_t begin, std::size_t end) const {
        return CumulativeHistogram{
            std::span<const float>(
                cdf.data() + begin,
                end - begin
            )
        };
    }
};

template<std::size_t N, std::integral... Offsets>
consteval auto make_cumulative_histogram(
    std::array<int, N> hello,
    Offsets... offsets
) {
    constexpr std::size_t K = sizeof...(Offsets);

    std::array<std::size_t, K + 2> boundaries{
        0, static_cast<std::size_t>(offsets)..., N
    };

    std::array<float, N> cdf{};
    std::array<HistogramInfo, K + 1> info{};

    for (std::size_t i = 0; i < K + 1; ++i) {
        const auto first = boundaries[i];
        const auto last = boundaries[i + 1];

        const int sum = std::accumulate(
            hello.begin() + first,
            hello.begin() + last,
            0
        );

        int cumulative = 0;

        for (std::size_t j = first; j < last; ++j) {
            cumulative += hello[j];
            cdf[j] = static_cast<float>(cumulative) / sum;
        }

        info[i] = HistogramInfo{
            static_cast<int>(first),
            static_cast<std::uint32_t>(first),
            static_cast<std::uint32_t>(last)
        };
    }

    return HistogramTable<CumulativeStorage<N>, K + 1>{
        CumulativeStorage<N>{cdf},
        info
    };
}
#endif //FASTCHOICEMODEL_HISTOGRAM_HPP
