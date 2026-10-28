//
// Created by fi7528 on 16.10.2026.
//

#include "gumbel.h"
#include <stdint.h>
#include <math.h>
#include <time.h>

uint32_t pcg32_random(PCG32 *rng);

// Initialize RNG with a seed and stream identifier.
void pcg32_seed(PCG32 *rng, uint64_t seed, uint64_t stream) {
    rng->state = 0;
    rng->inc = (stream << 1u) | 1u;

    pcg32_random(rng);
    rng->state += seed;
    pcg32_random(rng);
}

// Generate uniformly distributed 32-bit integer.
uint32_t pcg32_random(PCG32 *rng) {
    uint64_t oldstate = rng->state;

    rng->state = oldstate * 6364136223846793005ULL
                 + rng->inc;

    uint32_t xorshifted =
            (uint32_t) (((oldstate >> 18u) ^ oldstate) >> 27u);

    uint32_t rot = (uint32_t) (oldstate >> 59u);

    return (xorshifted >> rot) |
           (xorshifted << ((-rot) & 31));
}

// Generate double strictly between 0 and 1.
double pcg32_double(PCG32 *rng) {
    return ((double) pcg32_random(rng) + 0.5)
           * (1.0 / 4294967296.0);
}

void gumbels(double *targets, int n, PCG32 *rng) {
    for (int i = 0; i < n; i++) {
        double u = pcg32_double(rng);
        targets[i] = -log(-log(u));
    }
}

void random_array(double *restrict out, int n, PCG32 *rng) {
    for (int i = 0; i < n; i++)
        out[i] = pcg32_double(rng);
}

void random_array_parallel(double *out, int n, PCG32 rng[4]) {
    int i = 0;

    for (; i + 3 < n; i += 4) {
        out[i]     = pcg32_double(&rng[0]);
        out[i + 1] = pcg32_double(&rng[1]);
        out[i + 2] = pcg32_double(&rng[2]);
        out[i + 3] = pcg32_double(&rng[3]);
    }

    for (; i < n; i++)
        out[i] = pcg32_double(&rng[i & 3]);
}