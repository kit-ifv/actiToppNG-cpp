//
// Created by fi7528 on 30.10.2026.
//

#include "weekroutine/work_days_utility.hpp"
#include "weekroutine/avg_activityamount_utility.hpp"
#include "weekroutine/education_days_utility.hpp"
#include "weekroutine/leisure_days_utility.hpp"
#include "../include/fastchoice/selection/logit.hpp"
// extern "C" __declspec(noinline)
// void inspect_working_days(
//     const float* __restrict weights,
//     float* __restrict out,
//     const Person& person,
//     const Household& household,
//     const WeekRoutine &routine
// ) {
//     WorkingDaysUtility{weights}.utilities(
//         out, person, household
//     );
//
// }
extern "C" __declspec(noinline)
std::size_t inspect_mnl(
    const float* __restrict utilities,
    std::mt19937& rng
) {
    MultinomialLogit<8> mnl;

    return mnl.select(
        std::span<const float, 8>{utilities, 8},
        rng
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