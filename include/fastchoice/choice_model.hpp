//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_CHOICE_MODEL_HPP
#define FASTCHOICEMODEL_CHOICE_MODEL_HPP
#include <algorithm>
#include <stdexcept>

#include "selection/selection_strategy.hpp"
#include "utility/utility_model.hpp"

template<class Context, class U, class S>
requires UtilityModel<U, Context>
class ChoiceModel {
    [[no_unique_address]] U utility_model_;
    [[no_unique_address]] S strategy_;

public:
    static constexpr std::size_t alternative_count =
        U::alternative_count;

    ChoiceModel(U utilities, S strategy)
        : utility_model_(std::move(utilities)),
          strategy_(std::move(strategy)) {}

    template<class RNG>
    requires SelectionStrategy<S, RNG>
    std::size_t select(
        const Context& context,
        RNG& rng
    ) const {
        return select(context, 0, alternative_count, rng);
    }

    template<class RNG>
    requires SelectionStrategy<S, RNG>
    std::size_t select(
        const Context& context,
        std::size_t from,
        std::size_t to,
        RNG& rng
    ) const {
        if (from >= to || to > alternative_count)
            throw std::out_of_range("Invalid range");

        std::array<double, alternative_count> buffer;

        utility_model_.utilities(
            context, from, to, buffer.data()
        );

        auto u = std::span<const double>(
            buffer.data(), to - from
        );

        return from + strategy_.select(u, rng);
    }
};

#endif //FASTCHOICEMODEL_CHOICE_MODEL_HPP