//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_UTILITY_MODEL_HPP
#define FASTCHOICEMODEL_UTILITY_MODEL_HPP
#include <cstdio>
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

#endif //FASTCHOICEMODEL_UTILITY_MODEL_HPP