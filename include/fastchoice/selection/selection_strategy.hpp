//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_SELECTION_STRATEGY_HPP
#define FASTCHOICEMODEL_SELECTION_STRATEGY_HPP
#include <span>

template<typename S, typename RNG>
concept SelectionStrategy = requires(
    const S &strategy,
    std::span<const double> utilities,
    RNG &rng
)
{
    {
        strategy.select(utilities, rng)
    }
    -> std::same_as<size_t>;
};

#endif //FASTCHOICEMODEL_SELECTION_STRATEGY_HPP