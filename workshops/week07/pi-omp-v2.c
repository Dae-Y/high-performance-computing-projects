/*
 * =======================================================================================
 * File:           pi-omp-v2.c (Exercise 3)
 * Exercise:       Exercise 3 — Optimized PI Calculation via Clean Reduction
 * * Why is this version better than Exercise 2?
 * 1. Minimalist Shared Variables: Removed redundant shared/default clauses.
 * A single loop with reduction is sufficient for this problem.
 * 2. Simplified Structure: Focused purely on the parallelization hotspot,
 * making the code easier to maintain and read.
 * 3. Robust Portability: Maintained conditional compilation for non-OpenMP environments.
 * 4. Verification: Confirms that 'reduction(+:sum)' is the optimal solution
 * for safe and efficient parallel accumulation.
 * * Key Takeaway: "Reduction is the answer."
 * This version validates that handling the 'sum' variable with the reduction clause
 * prevents race conditions while maximizing performance.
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
    double start = 0.0, end = 0.0;

    // Start timing if OpenMP is supported
    #ifdef _OPENMP
        start = omp_get_wtime();
    #endif

    /* * Improved OpenMP Approach:
     * Using 'parallel for reduction' directly on the hotspot for maximum clarity.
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

