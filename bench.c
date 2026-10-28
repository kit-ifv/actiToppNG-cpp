#include <immintrin.h>
#include <stdio.h>
#include <windows.h>

#define NOPT 15
#define NSIT (1u << 20)

__declspec(align(32)) static double W[31][16];   /* slots 0..30, base = 30 */
static double P[NOPT][31];



/* variant A: full evaluation per option ("15 compiled functions" shape) */
static double util_scalar(const unsigned char* c, const double* p) {
    double u = p[30];
    if (c[0] < 6)  u += p[c[0]];
    if (c[1] < 4)  u += p[6  + c[1]];
    if (c[2])      u += p[10];
    if (c[3] < 4)  u += p[11 + c[3]];
    if (c[4] < 5)  u += p[15 + c[4]];
    if (c[5] < 4)  u += p[20 + c[5]];
    if (c[6])      u += p[24];
    if (c[7] == 1) u += p[25];
    if (c[7] == 2) u += p[26];
    if (c[8] < 1)  u += p[27];
    if (c[9] < 2)  u += p[28 + c[9]];
    return u;
}

/* variant B: select slots once, add all 15 coefficients per slot in 4-wide SIMD */
static void util_table(const unsigned char* c, double* out) {
    __m256d a0 = _mm256_setzero_pd(), a1 = a0, a2 = a0, a3 = a0;
    const double* r;
#define ADD(r0) a0 = _mm256_add_pd(a0, _mm256_loadu_pd(r0)); \
                a1 = _mm256_add_pd(a1, _mm256_loadu_pd((r0) + 4)); \
                a2 = _mm256_add_pd(a2, _mm256_loadu_pd((r0) + 8)); \
                a3 = _mm256_add_pd(a3, _mm256_loadu_pd((r0) + 12))
    ADD(W[30]);                                        /* base, always */
    if (c[0] < 6)  { r = W[c[0]];      ADD(r); }
    if (c[1] < 4)  { r = W[6 + c[1]];  ADD(r); }
    if (c[2])      { r = W[10];        ADD(r); }
    if (c[3] < 4)  { r = W[11 + c[3]]; ADD(r); }
    if (c[4] < 5)  { r = W[15 + c[4]]; ADD(r); }
    if (c[5] < 4)  { r = W[20 + c[5]]; ADD(r); }
    if (c[6])      { r = W[24];        ADD(r); }
    if (c[7] == 1) { r = W[25];        ADD(r); }
    if (c[7] == 2) { r = W[26];        ADD(r); }
    if (c[8] < 1)  { r = W[27];        ADD(r); }
    if (c[9] < 2)  { r = W[28 + c[9]]; ADD(r); }
#undef ADD
    _mm256_storeu_pd(out, a0); _mm256_storeu_pd(out + 4, a1);
    _mm256_storeu_pd(out + 8, a2); _mm256_storeu_pd(out + 12, a3);
}

int main(void) {
    /* init loop: */
    for (int f = 0; f < 31; ++f)
        for (int o = 0; o < NOPT; ++o) { W[f][o] = 0.1*f + o; P[o][f] = W[f][o]; }

    LARGE_INTEGER freq, t0, t1;
    QueryPerformanceFrequency(&freq);
    unsigned x = 12345u;
    volatile double sink = 0.0;          /* volatile: forces accumulation to happen */

    QueryPerformanceCounter(&t0);
    for (int i = 0; i < NSIT; ++i) {
        unsigned char c[10];
        for (int k = 0; k < 10; ++k) c[k] = (unsigned char)((x = x*1664525u + 1013904223u) >> 24) % 8;
        double u = 0.0;
        for (int o = 0; o < NOPT; ++o) u += util_scalar(c, P[o]);
        sink += u;
    }
    QueryPerformanceCounter(&t1);
    printf("per-option eval : %7.1f us (chk %.3f)\n", (t1.QuadPart - t0.QuadPart)*1e6/freq.QuadPart, sink);

    x = 12345u;
    sink = 0.0;

    QueryPerformanceCounter(&t0);
    for (int i = 0; i < NSIT; ++i) {
        unsigned char c[10];
        for (int k = 0; k < 10; ++k)
            c[k] = (unsigned char)((x = x*1664525u + 1013904223u) >> 24) % 8;

        double u[16];
        util_table(c, u);

        double s = 0.0;
        for (int o = 0; o < NOPT; ++o)
            s += u[o];

        sink += s;
    }
    QueryPerformanceCounter(&t1);

    printf("table + AVX2    : %7.1f us (chk %.3f)\n", (t1.QuadPart - t0.QuadPart)*1e6/freq.QuadPart, sink);
    return 0;
}