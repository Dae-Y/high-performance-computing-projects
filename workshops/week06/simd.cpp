/*
 * Date: 2026-03-26
 *
 * #pragma omp simd forces vectorization of the loop.
 * The compiler generates SIMD instructions (e.g., AVX2/AVX-512).
 * Each iteration C[i] = A[i] + B[i] is independent → perfect for SIMD.
 * This is the simplest form of OpenMP SIMD.
 */

#include <omp.h>
#include <stdio.h>

#define N 1024

float A[N], B[N], C[N];

int main() {
    for (int i = 0; i < N; i++) {
        A[i] = i * 1.0f;
        B[i] = i * 2.0f;
    }

    #pragma omp simd
    for (int i = 0; i < N; i++) {
        C[i] = A[i] + B[i];
    }

    printf("C[10] = %f\n", C[10]);
    return 0;
}
