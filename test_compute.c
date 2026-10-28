//
// Created by fi7528 on 16.10.2026.
//

#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "gumbel.h"
#include "library.h"

int main(void) {
    PCG32 rng;
    pcg32_seed(&rng, 12345, 1);
    double utilities[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    double gumbel[5];

    gumbels(gumbel, 5, &rng);
    double result = compute(utilities, 5, &rng);
    printf("Macarena: [");
    for (int i = 0; i < 5; i++) {
        // printf("%s%f", i == 0 ? "" : ", ", utilities[i]);
        printf("%s%f", i == 0 ? "" : ", ", gumbel[i]);
    }
    printf("]\n");

    printf("result: %f\n", result);
    // sum(x*x + 2*x) = 55 + 30 = 85
    assert(fabs(result - 55.0) < 1e-9);

    return 0;
}
