#include "library.h"
#include <stdint.h>
#include <string.h>


#include <math.h>

#define LOG2E 1.4426950408889634
#define TWO_POW_52 4503599627370496.0
// choice.c
int compute(double *utilities, int n, double rnd) {
    double sum = 0.0;

    for (int i = 0; i < n; i++) {
        double exp1 = exp(utilities[i]);
        utilities[i] = exp1;
        sum += exp1;
    }
    double probability_accumulator =.0;
    for (int i = 0; i < n; i++) {
        probability_accumulator += utilities[i] / sum;
        if (probability_accumulator >= rnd) {
            return i;
        }
    }

    return -1;
}

// double fastExp(double x) {
//     // Handle values outside the normal double range
//     if (x < -700.0 || x > 700.0)
//         return exp(x);
//
//     // Convert e^x to 2^y
//     double y = x * LOG2E;
//
//     // Split into integer and fractional components
//     int64_t exponent = (int64_t)y;
//     if (y < (double)exponent)
//         exponent--;
//
//     double m = y - (double)exponent;
//
//     // Approximate 2^m using a corrected linear interpolation
//     double mantissa = m - 0.34 * m * (1.0 - m);
//
//     // Construct IEEE-754 double bits
//     uint64_t bits = ((uint64_t)(exponent + 1023) << 52)
//                   | (uint64_t)(mantissa * TWO_POW_52);
//
//     double result;
//     memcpy(&result, &bits, sizeof(result));
//     return result;
// }
// double veryFastExp(double x) {
//     // Valid for ordinary finite values in this range
//     if (x < -700.0 || x > 700.0)
//         return exp(x);
//
//     const double scale = 6497320848556798.0;
//     const double bias = 4607182418800017408.0;
//
//     int64_t bits = (int64_t)(scale * x + bias);
//
//     double result;
//     memcpy(&result, &bits, sizeof(result));
//     return result;
// }
// double computeEvil(double *utilities, int n) {
//     double sum = 0.0;
//     for ( int i = 0; i < n; i++) {
//         double fast_exp = veryFastExp(utilities[i]);
//         utilities[i] = fast_exp;
//         sum += fast_exp;
//     }
//     return sum;
// }
