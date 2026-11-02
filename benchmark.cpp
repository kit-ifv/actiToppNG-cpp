//
// Created by fi7528 on 02.11.2026.
//

#include <chrono>
#include <cwchar>
#include <iostream>

#include "weekroutine/avg_activityamount_utility.hpp"
extern "C" __declspec(noinline)
void benchmarkUtility(
    const ActivityAmountUtility& model,
    float* out,
    const Person& person,
    const Household& household
) {
    model.utilities(out, person, household);
}
int main() {
    constexpr std::size_t iterations = 1000'000'000;

    const ActivityAmountUtility model{
        activityAmountWeights.data()  // Adjust to your coefficient array name
    };

    Person person{};
    Household household{};

    // Set representative characteristics here.
    // person.employment_category = ...;
    // person.age_category = ...;
    // household.area_category = ...;

    std::array<float, ActivityAmountUtility::alternative_count> out{};

    // Warm-up
    for (std::size_t i = 0; i < 100'000; ++i) {
        benchmarkUtility(model, out.data(), person, household);
    }

    volatile float sink = 0.0f;

    const auto start = std::chrono::steady_clock::now();

    for (std::size_t i = 0; i < iterations; ++i) {
        benchmarkUtility(model, out.data(), person, household);

        // Prevent the compiler from removing the calculation.
        sink = out[i % out.size()];
    }

    const auto end = std::chrono::steady_clock::now();

    const double seconds =
        std::chrono::duration<double>(end - start).count();

    std::cout
        << "Iterations: " << iterations << '\n'
        << "Total:      " << seconds << " s\n"
        << "Per call:   " << seconds * 1e9 / iterations << " ns\n"
        << "Calls/sec:  " << iterations / seconds << '\n'
        << "Checksum:   " << sink << '\n';
}
