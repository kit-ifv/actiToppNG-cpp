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
    const M& model,
    const Context& context,
    std::size_t from,
    std::size_t to,
    double* out
) {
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
        evaluator_(std::move(evaluator)) {}

    void utilities(
        const Context& context,
        std::size_t from,
        std::size_t to,
        double* out
    ) const {
        for (std::size_t i = from; i < to; ++i)
            out[i - from] = std::invoke(
                evaluator_, context, parameters_[i]
            );
    }
};
template<typename T>
concept CategoricalContext = requires(const T& context) {
    { context.data() } -> std::convertible_to<const std::uint32_t*>;
    { context.size() } -> std::convertible_to<std::size_t>;
};


template<CategoricalContext Context, std::size_t N>
class CategoricalUtilityModel {
public:
    static constexpr std::size_t alternative_count = N;

    void utilities(
        const Context& context,
        std::size_t from,
        std::size_t to,
        double* out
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
        : functions_(std::move(functions)...) {}

    void utilities(
        const Context& context,
        std::size_t from,
        std::size_t to,
        double* out
    ) const {
        std::size_t i = 0;

        std::apply([&](const auto&... fn) {
            (([&] {
                if (i >= from && i < to)
                    out[i - from] = std::invoke(fn, context);
                ++i;
            }()), ...);
        }, functions_);
    }
};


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

struct MaximumUtility {
    template<typename RNG>
    size_t select(std::span<const double> u, RNG &) const {
        return std::ranges::max_element(u) - u.begin();
    }
};


struct Person {
    double income;
};

template<size_t N, typename Strategy = MultinomialLogit>
class HomogeneousChoiceModel {
    std::array<std::array<double, 2>, N> coefficients_;
    [[no_unique_address]] Strategy strategy_;

public:
    explicit HomogeneousChoiceModel(
        std::array<std::array<double, 2>, N> coefficients
    ) : coefficients_(coefficients) {
    }

    void utilities(
        const Person &person,
        size_t from,
        size_t to,
        double *out
    ) const {
        for (size_t i = from; i < to; ++i)
            out[i - from] = coefficients_[i][0]
                            + coefficients_[i][1] * person.income;
    }

    template<typename RNG>
    size_t select(const Person &person, RNG &rng) const {
        return select(person, 0, N, rng);
    }

    template<typename RNG>
    size_t select(
        const Person &person,
        const size_t from,
        const size_t to,
        RNG &rng
    ) const {
        if (from >= to || to > N)
            throw std::out_of_range("Invalid range");

        std::array<double, N> u{};
        utilities(person, from, to, u.data());

        // Simple deterministic maximum utility selection for testing
        auto best = std::max_element(
            u.begin(), u.begin() + (to - from)
        );

        return from + strategy_.select(
                   std::span<const double>(u.data(), to - from),
                   rng
               );
    }
};

template<class E, class Context>
concept FeatureExtractor = requires(const E& e, const Context& c, double* out) {
    { E::feature_count } -> std::convertible_to<std::size_t>;
    { e.features(c, out) } -> std::same_as<void>;
};
template<class Context, class Extractor, std::size_t N, class Parameters>
    requires FeatureExtractor<Extractor, Context>
class SimdUtilityModel {
    static constexpr std::size_t F = Extractor::feature_count;
    static constexpr std::size_t V = (N + 3) / 4 * 4;     // pad to 4-lane groups
    static constexpr std::size_t G = V / 4;

    alignas(32) std::array<std::array<double, V>, F> w_{};   // [feature][alt]
    [[no_unique_address]] [[msvc::no_unique_address]] Extractor ex_;

public:
    static constexpr std::size_t alternative_count = N;

    /* named-parameter interface: per-alternative Parameters + feature map */
    SimdUtilityModel(
        std::array<Parameters, N> perAlt,
        std::array<double Parameters::*, F> map,   // which field is which feature
        Extractor ex
    ) : ex_(std::move(ex)) {
        for (std::size_t a = 0; a < N; ++a)              // one-time transpose
            for (std::size_t f = 0; f < F; ++f)
                w_[f][a] = perAlt[a].*(map[f]);
    }

    void utilities(const Context& c, std::size_t from, std::size_t to,
                   double* out) const;
};


template<class Context, class Extractor, std::size_t N, class Parameters> requires FeatureExtractor<Extractor, Context>
void SimdUtilityModel<Context, Extractor, N, Parameters>::utilities(const Context &c, std::size_t from, std::size_t to,
                                                                    double *out) const {
    alignas(32) double feat[F];
    ex_.features(c, feat);                           // extraction: once

#if (defined(__AVX2__) && defined(__FMA__)) || \
(defined(_MSC_VER) && defined(__AVX2__))
    alignas(32) double full[V];
    __m256d acc[G];
    for (std::size_t g = 0; g < G; ++g) acc[g] = _mm256_setzero_pd();
    for (std::size_t f = 0; f < F; ++f) {
        const __m256d x = _mm256_set1_pd(feat[f]);   // broadcast feature
        for (std::size_t g = 0; g < G; ++g)
            acc[g] = _mm256_fmadd_pd(
                _mm256_load_pd(w_[f].data() + g * 4), x, acc[g]);
    }
    for (std::size_t g = 0; g < G; ++g)
        _mm256_store_pd(full + g * 4, acc[g]);
#else
    double full[V] = {};
    for (std::size_t f = 0; f < F; ++f)
        for (std::size_t a = 0; a < V; ++a) full[a] += w_[f][a] * feat[f];
#endif
    for (std::size_t j = from; j < to; ++j)          // subrange copy
        out[j - from] = full[j];
}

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


#endif
