#ifndef FASTCHOICEMODEL_CHOICE_MODELS_HPP
#define FASTCHOICEMODEL_CHOICE_MODELS_HPP

#include <concepts>
#include <array>
#include <concepts>
#include <cstddef>
#include <random>
#include <span>
#include <algorithm>
#include <immintrin.h>
#include <stdexcept>

#include "include/fastchoice/selection/logit.hpp"


template<class M, class Context>
concept UtilityModel = requires(
    const M &model,
    const Context &context,
    std::size_t from,
    std::size_t to,
    double *out
)
        {
            { M::alternative_count } -> std::convertible_to<std::size_t>;
            { model.utilities(context, from, to, out) } -> std::same_as<void>;
        };


// 3. Utility implementations

// Same function, alternative-specific parameters
template<class Context, class Parameters, std::size_t N, class Evaluator>
class HomogeneousUtilityModel {
    std::array<Parameters, N> parameters_;
    [[no_unique_address]] Evaluator evaluator_;

public:
    static constexpr std::size_t alternative_count = N;

    HomogeneousUtilityModel(
        std::array<Parameters, N> parameters,
        Evaluator evaluator
    ) : parameters_(std::move(parameters)),
        evaluator_(std::move(evaluator)) {
    }

    void utilities(
        const Context &context,
        std::size_t from,
        std::size_t to,
        double *out
    ) const {
        for (std::size_t i = from; i < to; ++i)
            out[i - from] = std::invoke(
                evaluator_, context, parameters_[i]
            );
    }
};

template<typename T>
concept CategoricalContext = requires(const T &context)
{
    { context.data() } -> std::convertible_to<const std::uint32_t *>;
    { context.size() } -> std::convertible_to<std::size_t>;
};


template<CategoricalContext Context, std::size_t N>
class CategoricalUtilityModel {
public:
    static constexpr std::size_t alternative_count = N;

    void utilities(
        const Context &context,
        std::size_t from,
        std::size_t to,
        double *out
    ) const;
};

// Different function for every alternative
template<class Context, class... Functions>
class HeterogeneousUtilityModel {
    std::tuple<Functions...> functions_;

public:
    static constexpr std::size_t alternative_count =
            sizeof...(Functions);

    explicit HeterogeneousUtilityModel(Functions... functions)
        : functions_(std::move(functions)...) {
    }

    void utilities(
        const Context &context,
        std::size_t from,
        std::size_t to,
        double *out
    ) const {
        std::size_t i = 0;

        std::apply([&](const auto &... fn) {
            (([&] {
                if (i >= from && i < to)
                    out[i - from] = std::invoke(fn, context);
                ++i;
            }()), ...);
        }, functions_);
    }
};


template<class S, class RNG, std::size_t N>
concept SelectionStrategy =
        requires(
    const S &strategy,
    std::span<const float, N> utilities,
    RNG &rng
)
        {
            {
                strategy.select(utilities, rng)
            }
            -> std::convertible_to<std::size_t>;
        };

struct MaximumUtility {
    template<typename RNG>
    size_t select(std::span<const double> u, RNG &) const {
        return std::ranges::max_element(u) - u.begin();
    }
};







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
          strategy_(std::move(strategy)) {
    }

    template<class RNG>
        requires SelectionStrategy<S, RNG>
    std::size_t select(
        const Context &context,
        RNG &rng
    ) const {
        return select(context, 0, alternative_count, rng);
    }

    template<class RNG>
        requires SelectionStrategy<S, RNG>
    std::size_t select(
        const Context &context,
        std::size_t from,
        std::size_t to,
        RNG &rng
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


#endif
