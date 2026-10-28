//
// Created by fi7528 on 16.10.2026.
//

#ifndef FASTCHOICEMODEL_GUMBEL_H
#define FASTCHOICEMODEL_GUMBEL_H
#include <stdint.h>
#include <stdlib.h>
#endif //FASTCHOICEMODEL_GUMBEL_H
typedef struct {
    uint64_t state;
    uint64_t inc;
} PCG32;
uint32_t pcg32_random(PCG32 *rng);
void gumbels(double* targets, int n,PCG32 *rng);
void pcg32_seed(PCG32 *rng, uint64_t seed, uint64_t stream) ;

void random_array(double *restrict out, int n, PCG32 *rng);
void random_array_parallel(double *out, int n, PCG32 rng[4]);