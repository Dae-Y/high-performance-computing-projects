/*
 * Date: 2026-03-26
 * Goal: Outer loops → parallelized
 *	Inner long loop → vectorized with #pragma omp simd
 *	This is a classic “tile outer loops, SIMD inner loop” pattern.
 *
 * The outer loops (jj, ii) are parallelized using #pragma omp parallel for collapse(2).
 * The inner long loop (k) is vectorized using #pragma omp simd.
 * Each SIMD iteration computes 4 rows × T columns tile.
 * This pattern is used in blocked matrix multiplication and stencil codes.
 */

#include <omp.h>
#include <stdio.h>

const int N = 128;
const int T = 4;

float A[N*N], B[N*N], C[T*T];

int main() {
    // init
    for (int i = 0; i < N*N; i++) {
        A[i] = 1.0f;
        B[i] = 2.0f;
    }
    for (int i = 0; i < T*T; i++) C[i] = 0.0f;

    #pragma omp parallel for collapse(2)
    for (int jj = 0; jj < N; jj += T)
    for (int ii = 0; ii < N; ii += T) {

        #pragma omp simd
        for (int k = 0; k < N; k++) {
            for (int i = 0; i < T; i++) {
                C[0*T + i] += A[(jj+0)*N + k] * B[(ii+i)*N + k];
                C[1*T + i] += A[(jj+1)*N + k] * B[(ii+i)*N + k];
                C[2*T + i] += A[(jj+2)*N + k] * B[(ii+i)*N + k];
                C[3*T + i] += A[(jj+3)*N + k] * B[(ii+i)*N + k];
            }
        }
    }

    printf("C[0] = %f\n", C[0]);
    return 0;
}
