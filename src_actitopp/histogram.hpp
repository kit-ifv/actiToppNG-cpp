//
// Created by fi7528 on 02.11.2026.
//

#ifndef FASTCHOICEMODEL_HISTOGRAM_HPP
#define FASTCHOICEMODEL_HISTOGRAM_HPP
#include <random>
#include <span>

struct Histogram {
    int offset;
    std::span<const float> cdf;

    template<class RNG>
    int sample(RNG& rng) const {
        std::uniform_real_distribution<float> uniform(0.0f, 1.0f);
        const float p = uniform(rng);

        const auto it = std::ranges::lower_bound(cdf, p);

        return offset + static_cast<int>(
            std::min<std::size_t>(it - cdf.begin(), cdf.size() - 1)
        );
    }
};
#endif //FASTCHOICEMODEL_HISTOGRAM_HPP