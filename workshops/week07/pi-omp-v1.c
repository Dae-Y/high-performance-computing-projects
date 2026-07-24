/*
 * =======================================================================================
 * File:           pi-omp-v1.c
 * Exercise:       Exercise 2 Computing PI using OpenMP (Version 1)
 * * Key Points:
 * 1. Parallelization: Parallelized the for-loop that accumulates the 'sum'.
 * 2. Reduction: Used the 'reduction(+:sum)' clause to safely aggregate partial sums
 * from each thread, preventing data races.
 * 3. Timing: Measured execution time using 'omp_get_wtime()'.
 * 4. Portability: Implemented '#ifdef _OPENMP' to ensure the code compiles
 * even in environments without OpenMP support.
 * * Compilation:
 * g++ -O3 -fopenmp pi-omp-v1.c -o pi-omp-v1
 * * Execution Example (4 Threads):
 * OMP_NUM_THREADS=4 ./pi-omp-v1
 * =======================================================================================
 */

#include <stdio.h>

#ifdef _OPENMP
    #include <omp.h>
#endif

int main() {
    long long N = 100000000;   // Number of steps
    double step = 1.0 / (double)N;
    double sum = 0.0;
    double start, end;

    // Start timing
    #ifdef _OPENMP
        start = omp_get_wtime();
    #else
        start = 0.0;
    #endif

    /* * Parallel Region:
     * The 'reduction(+:sum)' clause ensures each thread has a private copy of 'sum',
     * which is then automatically combined at the end of the loop to avoid race conditions.
     */
    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    double pi = step * sum;

    // End timing and output results
    #ifdef _OPENMP
        end = omp_get_wtime();
        printf("Execution Time: %f seconds\n", end - start);
    #endif

    printf("Approximate pi = %.12f\n", pi);

    return 0;
}

