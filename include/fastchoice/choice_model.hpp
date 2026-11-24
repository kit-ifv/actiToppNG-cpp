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

struct ChoiceLog {
    std::vector<std::uint64_t> choices;
    std::map<std::pair<std::size_t, std::size_t>, std::uint64_t> ranges;
};

inline auto &choiceLogs() {
    static std::map<std::string, ChoiceLog> logs;
    return logs;
}

template<class U>
struct ChoiceLogger {
    void log(std::size_t choice, std::size_t from, std::size_t to) const {
        static auto &log = choiceLogs().try_emplace(
            typeid(U).name(),
            ChoiceLog{
                std::vector<std::uint64_t>(U::alternative_count, 0),
                {}
            }
        ).first->second;

        ++log.choices[choice];
        ++log.ranges[{from, to}];
    }

    void log(std::size_t choice) const {
        log(choice, 0, U::alternative_count);
    }
};

template<class U, class S, class Logger>
class ChoiceModel {
    [[msvc::no_unique_address]] U utility_;
    [[msvc::no_unique_address]] S strategy_;
    [[msvc::no_unique_address]] Logger logger_;

public:
    ChoiceModel(U utility, S strategy, Logger logger)
        : utility_(std::move(utility)),
          strategy_(std::move(strategy)),
          logger_(std::move(logger)) {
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
        logger_.log(select);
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
        logger_.log(select, from, to);
        return select;
    }

    template<class RNG, class Modifier, class... Args>
        requires UtilityModel<U, Args...> &&
                 SubrangeSelectionStrategy<S, RNG>
    std::size_t selectModified(
        RNG &rng,
        std::size_t from,
        std::size_t to,
        Modifier modifier,
        const Args &... args
    ) const {
        constexpr auto N = U::alternative_count;

        if (from >= to || to > N)
            throw std::out_of_range("Invalid range");

        std::array<float, U::output_size> buffer;
        utility_.utilities(buffer.data(), args...);

        for (std::size_t i = from; i < to; ++i)
            buffer[i] = modifier(i, buffer[i]);

        const auto selected = from + strategy_.select(
                                  std::span<const float>{buffer.data() + from, to - from},
                                  rng
                              );

        logger_.log(selected, from, to);
        return selected;
    }
};

template<class U>
auto make_logit_choice_model(U utility = {}) {
    constexpr std::size_t N = U::alternative_count;

    return ChoiceModel<U, MultinomialLogit<N>, ChoiceLogger<U> >{
        std::move(utility),
        MultinomialLogit<N>{},
        ChoiceLogger<U>{}
    };
}
#endif //FASTCHOICEMODEL_CHOICE_MODEL_HPP
