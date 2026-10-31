//
// Created by fi7528 on 01.11.2026.
//

#ifndef FASTCHOICEMODEL_OFFSETBUILDER_HPP
#define FASTCHOICEMODEL_OFFSETBUILDER_HPP
#include <cwchar>

struct OffsetBuilder {
    std::size_t position = 0;

    consteval std::size_t scalar() {
        return next(1);
    }

    consteval std::size_t boolean() {
        return next(2);
    }

    template<class E>
    consteval std::size_t category() {
        return next(static_cast<std::size_t>(E::COUNT));
    }

private:
    consteval std::size_t next(std::size_t size) {
        const auto offset = position;
        position += size;
        return offset;
    }
};
#endif //FASTCHOICEMODEL_OFFSETBUILDER_HPP