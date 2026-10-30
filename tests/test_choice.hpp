//
// Created by fi7528 on 29.10.2026.
//

#ifndef FASTCHOICEMODEL_TEST_CHOICE_HPP
#define FASTCHOICEMODEL_TEST_CHOICE_HPP
#include <fastchoice/choice_model.hpp>
#include <fastchoice/selection/logit.hpp>

#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <random>

#include <fastchoice/choice_model.hpp>
#include <fastchoice/selection/logit.hpp>
#include <fastchoice/selection/selection_strategy.hpp>
#include <fastchoice/utility/utility_model.hpp>

struct Person {
    double income;
};

struct TestUtilities {
    static constexpr std::size_t alternative_count = 3;

    void utilities(
        std::size_t from,
        std::size_t to,
        double* out,
        const Person& p
    ) const {
        const std::array<double, 3> values{
            1.0 + 0.2 * p.income,
            2.0 + 0.1 * p.income,
            0.5 * p.income
        };

        for (std::size_t i = from; i < to; ++i)
            out[i - from] = values[i];
    }
};



#endif //FASTCHOICEMODEL_TEST_CHOICE_HPP