#include "choice_models.hpp"

#include <cassert>
#include <iostream>

struct Parameters {
    double intercept;
    double income_coefficient;
};

struct PersonFeatures {
    static constexpr std::size_t feature_count = 2;

    void features(const Person &p, double *f) const {
        f[0] = 1.0; // intercept slot
        f[1] = p.income; // continuous feature
    }
};

int main() {
    std::mt19937 rng(12345);
    Person person{10.0};

    // Homogeneous model
    auto evaluator = [](const Person &p, const Parameters &b) {
        return b.intercept + b.income_coefficient * p.income;
    };

    using H = HomogeneousUtilityModel<Person, Parameters, 3, decltype(evaluator)>;
    H homogeneous(
        {
            {
                {1.0, 0.2},
                {2.0, 0.1},
                {0.0, 0.5}
            }
        },
        evaluator
    );

    using S = SimdUtilityModel<Person, PersonFeatures, 3, Parameters>;
    S simd(
        {{{1.0, 0.2}, {2.0, 0.1}, {0.0, 0.5}}}, // arg 1: std::array<Parameters,3>
        {
            &Parameters::intercept, // arg 2: std::array<double Parameters::*,2>
            &Parameters::income_coefficient
        },
        PersonFeatures{} // arg 3: extractor
    );

    /* equivalence check against the scalar oracle: */
    double ref[3], got[3];
    homogeneous.utilities(person, 0, 3, ref);
    simd.utilities(person, 0, 3, got);
    for (std::size_t i = 0; i < 3; ++i) {

        assert(std::abs(ref[i] - got[i]) < 1e-12);
        std::cout << ref[i] << " : " << got[i] <<std::endl;
    }

    ChoiceModel<Person, S, MultinomialLogit> model2(simd, MultinomialLogit{});
    std::cout << "SIMD [0,2): " << model2.select(person, 0, 2, rng) << '\n';


    ChoiceModel<Person, H, MultinomialLogit> model(homogeneous, MultinomialLogit{});


    std::cout << "Range [0,2): "
            << model.select(person, 0, 2, rng) << '\n'
            << model.select(person, 0, 2, rng) << '\n'
            << model.select(person, 0, 2, rng) << '\n'
            << model.select(person, 0, 2, rng) << '\n'
            << model.select(person, 0, 2, rng) << '\n';
}
