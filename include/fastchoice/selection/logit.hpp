//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_LOGIT_HPP
#define FASTCHOICEMODEL_LOGIT_HPP

#include <concepts>
#include <random>
#include <span>
#include <algorithm>

template<std::size_t N>
struct MultinomialLogit {
    template<class RNG>
    [[nodiscard]] std::size_t select(
        std::span<const double> utilities,
        RNG& rng
    ) const {
        if (utilities.empty() || utilities.size() > N)
            throw std::invalid_argument("Invalid utility count");

        const double max = *std::max_element(
            utilities.begin(), utilities.end()
        );

        std::array<double, N> weights;
        double sum = 0.0;

        for (std::size_t i = 0; i < utilities.size(); ++i) {
            weights[i] = std::exp(utilities[i] - max);
            sum += weights[i];
        }

        double threshold =
            std::generate_canonical<double, 53>(rng) * sum;

        for (std::size_t i = 0; i < utilities.size(); ++i) {
            threshold -= weights[i];

            if (threshold < 0.0)
                return i;
        }

        return utilities.size() - 1;
    }
};
#endif //FASTCHOICEMODEL_LOGIT_HPP