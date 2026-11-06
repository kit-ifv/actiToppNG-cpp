//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_SELECTION_STRATEGY_HPP
#define FASTCHOICEMODEL_SELECTION_STRATEGY_HPP
#include <span>

template<class S, class RNG, std::size_t N>
concept SelectionStrategy =
    requires(
        const S& strategy,
        std::span<const float, N> utilities,
        RNG& rng
    ) {
    { strategy.select(utilities, rng) }
    -> std::convertible_to<std::size_t>;
    };

template<class S, class RNG>
concept SubrangeSelectionStrategy =
    requires(
        const S& strategy,
        std::span<const float> utilities,
        RNG& rng
    ) {
    { strategy.select(utilities, rng) }
    -> std::convertible_to<std::size_t>;
    };

#endif //FASTCHOICEMODEL_SELECTION_STRATEGY_HPP