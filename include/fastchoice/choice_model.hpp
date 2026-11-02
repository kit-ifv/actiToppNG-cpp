//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_CHOICE_MODEL_HPP
#define FASTCHOICEMODEL_CHOICE_MODEL_HPP
#include <algorithm>
#include <stdexcept>

#include "selection/selection_strategy.hpp"
#include "utility/utility_model.hpp"

template<class U, class S>
class ChoiceModel {
    [[msvc::no_unique_address]] U utility_;
    [[msvc::no_unique_address]] S strategy_;

public:
    ChoiceModel(U utility, S strategy)
        : utility_(std::move(utility)),
          strategy_(std::move(strategy)) {
    }
    template<class... Args>
        requires UtilityModel<U, Args...>
    [[nodiscard]] std::array<float, U::alternative_count>
    utilities(const Args&... args) const {
        constexpr auto N = U::alternative_count;

        std::array<float, N> buffer{};
        utility_.utilities(buffer.data(), args...);

        return buffer;
    }

    // Calculate utilities for a subset.
    // Valid results occupy indices [0, to - from).
    // template<class... Args>
    //     requires UtilityModel<U, Args...>
    // [[nodiscard]] std::array<float, U::alternative_count>
    // utilities(
    //     std::size_t from,
    //     std::size_t to,
    //     const Args&... args
    // ) const {
    //     constexpr auto N = U::alternative_count;
    //
    //     if (from >= to || to > N)
    //         throw std::out_of_range("Invalid range");
    //
    //     std::array<float, N> buffer{};
    //     utility_.utilities(buffer.data(), args...);
    //
    //     return buffer;
    // }
    template<class RNG, class... Args>
        requires UtilityModel<U, Args...> && SelectionStrategy<S, RNG>
    std::size_t select(RNG &rng, const Args &... args) const {
        constexpr auto N = U::alternative_count;
        std::array<float, N> buffer;

        utility_.utilities(buffer.data(), args...);

        return strategy_.select(
            std::span<const float>(buffer), rng
        );
    }

    template<class RNG, class... Args>
        requires UtilityModel<U, Args...> && SelectionStrategy<S, RNG>
    std::size_t select(
        RNG &rng,
        std::size_t from,
        std::size_t to,
        const Args &... args
    ) const {
        constexpr auto N = U::alternative_count;

        if (from >= to || to > N)
            throw std::out_of_range("Invalid range");

        std::array<float, N> buffer;

        utility_.utilities(buffer.data(), args...);

        return from + strategy_.select(
            std::span<const float>(
                buffer.data() + from,
                to - from
            ),
            rng
        );
    }

};

#endif //FASTCHOICEMODEL_CHOICE_MODEL_HPP
