//
// Created by fi7528 on 13.11.2026.
//

#ifndef FASTCHOICEMODEL_START_TIME_CATEGORIES_HPP
#define FASTCHOICEMODEL_START_TIME_CATEGORIES_HPP
#include <cstdio>

[[nodiscard]]
constexpr std::size_t preferredStartCategory(const int startMinutes) noexcept {
    if (startMinutes >= 345 && startMinutes <= 375) return 0;
    if (startMinutes >= 405 && startMinutes <= 435) return 1;
    return 2; // OTHER
}
#endif //FASTCHOICEMODEL_START_TIME_CATEGORIES_HPP