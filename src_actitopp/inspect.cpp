//
// Created by fi7528 on 30.10.2026.
//

#include "working_days_utililty.hpp"

extern "C" __declspec(noinline)
void inspect_working_days(
    const double* weights,
    double* __restrict out,
    const Person& person,
    const Household& household
) {
    WorkingDaysUtility{weights}.utilities(
        0, 8, out, person, household
    );
}

// extern "C" __declspec(noinline)
// void inspect_simd(
//     const double* __restrict a,
//     const double* __restrict b,
//     double* __restrict out
// ) {
//     for (std::size_t i = 0; i < 8; ++i) {
//         out[i] = a[i] + b[i];
//     }
// }