#include "choice_models.hpp"

#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>

struct Parameters {
    double intercept;
    double income_coefficient;
};

struct PersonFeatures {
    static constexpr std::size_t feature_count = 2;

    void features(const Person& p, double* f) const {
        f[0] = 1.0;
        f[1] = p.income;
    }
};

int main() {
    constexpr std::size_t N = 64;
    constexpr std::size_t ITERATIONS = 10'000'000;

    const std::array<Parameters, N> coefficients{{
        {1.0, 0.2},
        {2.0, 0.1},
        {0.0, 0.5}
    }};

    auto evaluator = [](const Person& p, const Parameters& b) {
        return b.intercept + b.income_coefficient * p.income;
    };

    using H = HomogeneousUtilityModel<
        Person, Parameters, N, decltype(evaluator)
    >;

    using S = SimdUtilityModel<
        Person, PersonFeatures, N, Parameters
    >;

    H scalar(coefficients, evaluator);

    S simd(
        coefficients,
        {
            &Parameters::intercept,
            &Parameters::income_coefficient
        },
        PersonFeatures{}
    );

    // Correctness across varying inputs
    for (std::size_t j = 0; j < 1000; ++j) {
        Person person{static_cast<double>(j) * 0.1};

        double ref[N], got[N];

        scalar.utilities(person, 0, N, ref);
        simd.utilities(person, 0, N, got);

        for (std::size_t i = 0; i < N; ++i)
            assert(std::abs(ref[i] - got[i]) < 1e-12);
    }

    // Precompute inputs outside the timed region.
    constexpr std::size_t INPUT_COUNT = 1024;
    std::array<Person, INPUT_COUNT> persons{};

    for (std::size_t i = 0; i < INPUT_COUNT; ++i)
        persons[i].income = static_cast<double>(i) * 0.125;

    auto benchmark = [&](const auto& model, const char* name) {
        double checksum = 0.0;

        const auto start = std::chrono::steady_clock::now();

        for (std::size_t iteration = 0; iteration < ITERATIONS; ++iteration) {
            const Person& person = persons[iteration % INPUT_COUNT];

            double utilities[N];
            model.utilities(person, 0, N, utilities);

            for (double u : utilities)
                checksum += u;
        }

        const auto end = std::chrono::steady_clock::now();

        const double seconds =
            std::chrono::duration<double>(end - start).count();

        std::cout << std::fixed << std::setprecision(3)
                  << name
                  << " | " << seconds * 1000.0 << " ms"
                  << " | " << (ITERATIONS / seconds / 1e6) << " M eval/s"
                  << " | checksum: " << checksum << '\n';

        return seconds;
    };

    // Warm-up
    benchmark(scalar, "Scalar warmup");
    benchmark(simd,   "SIMD warmup");

    std::cout << "\nBenchmark:\n";

    const double scalarTime = benchmark(scalar, "Scalar");
    const double simdTime   = benchmark(simd,   "SIMD  ");

    std::cout << "\nSpeedup: "
              << scalarTime / simdTime << "x\n";
}