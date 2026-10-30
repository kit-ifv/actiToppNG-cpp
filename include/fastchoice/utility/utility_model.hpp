//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_UTILITY_MODEL_HPP
#define FASTCHOICEMODEL_UTILITY_MODEL_HPP
#include <cstdio>
template<class M, class... Args>
concept UtilityModel = requires(
    const M& model,
    std::size_t from,
    std::size_t to,
    double* out,
    const Args&... args
) {
    { M::alternative_count } -> std::convertible_to<std::size_t>;

    { model.utilities(from, to, out, args...) }
        -> std::same_as<void>;
};
#endif //FASTCHOICEMODEL_UTILITY_MODEL_HPP