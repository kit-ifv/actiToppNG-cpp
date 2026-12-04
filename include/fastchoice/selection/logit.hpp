//
// Created by fi7528 on 29.10.2026.
//
#ifndef FASTCHOICEMODEL_LOGIT_HPP
#define FASTCHOICEMODEL_LOGIT_HPP

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <concepts>
#include <cstddef>

#include <random>
#include <span>
#include <stdexcept>

// [[nodiscard]] constexpr float fast_exp_neg(float x) noexcept {
//     // Prevent IEEE-754 exponent underflow into subnormals/zeros/NaN
//     x = std::max(x, -87.0f);
//
//     // Split x * log2(e) into integer part `i` and fractional part `f` in [0, 1)
//     constexpr float log2e = 1.4426950408889634f;
//     const float t = x * log2e;
//     const float fi = std::floor(t);
//     const float f = t - fi;
//
//     // 3rd-degree minimax polynomial approximating 2^f on [0, 1) (~0.03% max relative error)
//     const float p = ((0.05550410866f * f + 0.24022650695f) * f + 0.69314718056f) * f + 1.0f;
//
//     // Add integer exponent `i` directly into the IEEE-754 float exponent bits
//     const auto bits = std::bit_cast<std::uint32_t>(p) +
//                       (static_cast<std::uint32_t>(static_cast<std::int32_t>(fi)) << 23);
//
//     return std::bit_cast<float>(bits);
// }

template<std::size_t N>
struct MultinomialLogit {
    static_assert(N > 0, "Choice set must not be empty");

    // Full choice set: extent known at compile time.
    template<class RNG>
    [[nodiscard]] std::size_t select(
        std::span<const float, N> utilities,
        RNG &rng
    ) const {
        return select_impl(utilities, rng);
    }

    // Subrange: extent determined at runtime.
    template<class RNG>
    [[nodiscard]] std::size_t select(
        std::span<const float> utilities,
        RNG &rng
    ) const {
        return select_impl(utilities, rng);
    }

private:
    template<std::size_t Extent, class RNG>
    [[nodiscard]] std::size_t select_impl(
        std::span<const float, Extent> utilities,
        RNG &rng
    ) const {
        if constexpr (Extent == std::dynamic_extent) {
            if (utilities.empty() || utilities.size() > N) {
                throw std::invalid_argument("Invalid utility count");
            }
        } else {
            static_assert(Extent == N);
        }


        float maximum = std::numeric_limits<float>::lowest();
        std::array<float, N> weights;
        const std::size_t n = utilities.size();
        float sum = .0f;
        #pragma omp simd reduction(max:maximum)
        for (auto i = 0; i < utilities.size(); ++i) {
            maximum = std::fmax(maximum, utilities[i]);
        }


        #pragma omp simd
        for (auto i = 0; i < utilities.size(); ++i) {
            weights[i] = utilities[i] - maximum;
        }
        #pragma omp simd
        for (auto i = 0; i < utilities.size(); ++i) {
            weights[i] = expf(weights[i]);
        }

        #pragma omp simd reduction(+:sum)
        for (int i = 0; i < weights.size(); ++i) {
            sum += weights[i];
        }

        float rnd =
        std::generate_canonical<float, 24>(rng) * sum;
        #pragma omp simd
        for (auto i = 0; i < utilities.size(); ++i) {
            weights[i] = weights[i] / sum;
        }
        for (auto i = 0; i < utilities.size(); ++i) {
            rnd -= weights[i];
            if (rnd < .0) {
                return i;
            }
        }
        return weights.size();


    }

};

#endif // FASTCHOICEMODEL_LOGIT_HPP
