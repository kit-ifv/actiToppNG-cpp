
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <windows.h>

#include "gumbel.h"
#include "library.h"

#define N 100000
#define REPEATS 1000
#define WARMUP 100
#define ROUNDS 10

volatile double sink = 0.0;

static double now_seconds(void) {
    LARGE_INTEGER counter, frequency;
    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&frequency);
    return (double)counter.QuadPart / (double)frequency.QuadPart;
}

// Benchmark exponentiation.
// Resetting inputs is outside the timed region.
static double benchmark_exp(
    double (*function)(double *, int),
    double *working,
    const double *original,
    int repeats
) {
    double elapsed = 0.0;

    for (int r = 0; r < repeats; r++) {
        memcpy(working, original, N * sizeof(double));

        double start = now_seconds();
        sink = function(working, N);
        elapsed += now_seconds() - start;
    }

    return elapsed;
}

// Benchmark Gumbel sampling using PCG32.
static double benchmark_gumbels(
    double *working,
    int repeats
) {
    PCG32 rng;
    pcg32_seed(&rng, 12345, 1);

    double start = now_seconds();

    for (int r = 0; r < repeats; r++) {
        gumbels(working, N, &rng);

        // Make output observable.
        sink = working[r % N];
    }

    return now_seconds() - start;
}

int main(void) {
    double *original = malloc(N * sizeof(double));
    double *working = malloc(N * sizeof(double));

    if (!original || !working) {
        fprintf(stderr, "Allocation failed\n");
        free(original);
        free(working);
        return 1;
    }

    for (int i = 0; i < N; i++) {
        original[i] = -10.0 + 20.0 * (double)i / N;
    }

    // Warmup
    benchmark_exp(compute, working, original, WARMUP);
    benchmark_exp(computeEvil, working, original, WARMUP);
    benchmark_gumbels(working, WARMUP);

    double standard_time = 0.0;
    double fast_time = 0.0;
    double gumbel_time = 0.0;

    for (int round = 0; round < ROUNDS; round++) {
        // Rotate execution order to reduce systematic bias.
        if (round % 2 == 0) {
            standard_time += benchmark_exp(
                compute, working, original, REPEATS
            );
            fast_time += benchmark_exp(
                computeEvil, working, original, REPEATS
            );
            gumbel_time += benchmark_gumbels(working, REPEATS);
        } else {
            gumbel_time += benchmark_gumbels(working, REPEATS);
            fast_time += benchmark_exp(
                computeEvil, working, original, REPEATS
            );
            standard_time += benchmark_exp(
                compute, working, original, REPEATS
            );
        }
    }

    double evaluations = (double)N * REPEATS * ROUNDS;

    printf("Standard exp():\n");
    printf("  Total time: %.4f seconds\n", standard_time);
    printf("  Time/element: %.3f ns\n\n",
           standard_time * 1e9 / evaluations);

    printf("Approximate fastExp():\n");
    printf("  Total time: %.4f seconds\n", fast_time);
    printf("  Time/element: %.3f ns\n\n",
           fast_time * 1e9 / evaluations);

    printf("PCG32 + Gumbel sampling:\n");
    printf("  Total time: %.4f seconds\n", gumbel_time);
    printf("  Time/sample: %.3f ns\n\n",
           gumbel_time * 1e9 / evaluations);

    printf("FastExp speedup: %.2fx\n",
           standard_time / fast_time);

    free(original);
    free(working);

    return 0;
}
