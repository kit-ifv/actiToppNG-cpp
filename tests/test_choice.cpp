//
// Created by fi7528 on 29.10.2026.
//

#include "test_choice.hpp"

using Logit = MultinomialLogit<3>;

static_assert(UtilityModel<TestUtilities, Person>);
static_assert(SelectionStrategy<Logit, std::mt19937>);

int main() {
    ChoiceModel<TestUtilities, Logit> model(
        TestUtilities{},
        Logit{}
    );

    Person person{10.0};
    std::mt19937 rng(12345);

    std::array<std::size_t, 3> counts{};

    for (int i = 0; i < 10'000; ++i) {
        auto selected = model.select(rng, person);

        if (selected >= 3)
            throw std::runtime_error("Invalid selection");

        ++counts[selected];

        auto subset = model.select(rng, 1, 3, person);

        if (subset < 1 || subset >= 3)
            throw std::runtime_error("Invalid subset selection");
    }

    std::cout << "Choice counts: "
              << counts[0] << ", "
              << counts[1] << ", "
              << counts[2] << '\n';
}