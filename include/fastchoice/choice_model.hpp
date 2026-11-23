//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_CHOICE_MODEL_HPP
#define FASTCHOICEMODEL_CHOICE_MODEL_HPP
#include <algorithm>
#include <map>
#include <stdexcept>

#include "selection/logit.hpp"
#include "selection/selection_strategy.hpp"
#include "utility/utility_model.hpp"
template<class U>
struct NoChoiceLogger {
    void operator()(std::size_t) const noexcept {
    }
};
template<std::size_t N>
struct ChoiceCounter {
    std::array<std::uint64_t, N> counts{};

    void operator()(std::size_t choice) noexcept {
        ++counts[choice];
    }
};

inline auto& choiceLogs() {
    static std::map<std::string, std::vector<std::uint64_t>> logs;
    return logs;
}

template<class U>
struct ChoiceLogger {
    void operator()(std::size_t choice) const {
        static auto& counts = choiceLogs().try_emplace(
            typeid(U).name(),
            U::alternative_count,
            std::uint64_t{0}
        ).first->second;

        ++counts[choice];
    }
};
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
    utilities(const Args &... args) const {
        constexpr auto N = U::alternative_count;

        std::array<float, N> buffer{};
        utility_.utilities(buffer.data(), args...);

        return buffer;
    }

    template<class RNG, class... Args>
        requires UtilityModel<U, Args...> &&
                 SelectionStrategy<S, RNG, U::alternative_count>
    std::size_t select(RNG &rng, const Args &... args) const {
        constexpr std::size_t N = U::alternative_count;

        std::array<float, U::output_size> buffer;

        utility_.utilities(buffer.data(), args...);

        auto select = strategy_.select(
            std::span<const float, N>{buffer.data(), N},
            rng
        );
        return select;
    }

    template<class RNG, class... Args>
        requires UtilityModel<U, Args...> &&
                 SubrangeSelectionStrategy<S, RNG>
    std::size_t select(
        RNG &rng,
        std::size_t from,
        std::size_t to,
        const Args &... args
    ) const {
        constexpr auto N = U::alternative_count;

        if (from >= to || to > N)
            throw std::out_of_range("Invalid range");

        alignas(32) std::array<float, U::output_size> buffer;

        utility_.utilities(buffer.data(), args...);

        auto select = from + strategy_.select(
                           std::span<const float>{buffer.data() + from, to - from},
                           rng
                       );
        return select;
    }
};

template<class U>
auto make_logit_choice_model(U utility = {}) {
    constexpr std::size_t N = U::alternative_count;

    return ChoiceModel<U, MultinomialLogit<N>>{
        std::move(utility),
        MultinomialLogit<N>{},
    };
}
#endif //FASTCHOICEMODEL_CHOICE_MODEL_HPP
