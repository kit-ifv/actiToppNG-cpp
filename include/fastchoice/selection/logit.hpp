//
// Created by fi7528 on 29.10.2026.
//
#ifndef FASTCHOICEMODEL_LOGIT_HPP
#define FASTCHOICEMODEL_LOGIT_HPP

#include <algorithm>
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <random>
#include <span>
#include <stdexcept>

template<std::size_t N>
struct MultinomialLogit {
    static_assert(N > 0, "Choice set must not be empty");

    // Full choice set: extent known at compile time.
    template<class RNG>
    [[nodiscard]] std::size_t select(
        std::span<const float, N> utilities,
        RNG& rng
    ) const {
        return select_impl(utilities, rng);
    }

    // Subrange: extent determined at runtime.
    template<class RNG>
    [[nodiscard]] std::size_t select(
        std::span<const float> utilities,
        RNG& rng
    ) const {
        return select_impl(utilities, rng);
    }

private:
    template<std::size_t Extent, class RNG>
    [[nodiscard]] std::size_t select_impl(
        std::span<const float, Extent> utilities,
        RNG& rng
    ) const {
        if constexpr (Extent == std::dynamic_extent) {
            if (utilities.empty() || utilities.size() > N) {
                throw std::invalid_argument("Invalid utility count");
            }
        } else {
            static_assert(Extent == N);
        }

        const float max =
            *std::ranges::max_element(utilities);

        std::array<float, N> weights;
        float sum = 0.0f;

        for (std::size_t i = 0; i < utilities.size(); ++i) {
            weights[i] = std::exp(utilities[i] - max);
            sum += weights[i];
        }

        float threshold =
            std::generate_canonical<float, 53>(rng) * sum;

        for (std::size_t i = 0; i < utilities.size(); ++i) {
            threshold -= weights[i];

            if (threshold < 0.0f) {
                return i;
            }
        }

        // Guard against floating-point rounding.
        return utilities.size() - 1;
    }
};

#endif // FASTCHOICEMODEL_LOGIT_HPP