#include <stdio.h>
#include <math.h>

#ifdef _OPENMP
#include <omp.h>
#endif

static long num_steps = 1000000000;
static long MIN_STEPS = 50000000;   // cutoff threshold: avoid creating too many tiny tasks

// f(x) = 4 / (1 + x^2)
double f(double x) {
    return 4.0 / (1.0 + x * x);
}

// Compute integral directly for a small interval (no tasks)
// This avoids task overhead dominating the computation.
double local_int(long start, long end, double step) {
    double sum = 0.0;
    for (long i = start; i < end; i++) {
        double x = (i + 0.5) * step;
        sum += f(x);
    }
    return sum;
}

// Recursive task-based integration
double integrate(long start, long end, double step) {
    long n = end - start;

    // 1) Task creation cutoff
    // If the interval is too small, creating tasks would cost more than computing directly.
    // So we stop recursion and compute the chunk locally.
    if (n <= MIN_STEPS) {
        return local_int(start, end, step);
    }

    long mid = start + n / 2;
    double left = 0.0, right = 0.0;

    // 2) Create tasks only for sufficiently large subproblems
    // Each task handles a large chunk of work, keeping task overhead small.
    #pragma omp task shared(left)
    left = integrate(start, mid, step);

    #pragma omp task shared(right)
    right = integrate(mid, end, step);

    // Wait for both tasks to finish before combining results
    #pragma omp taskwait
    return left + right;
}

int main() {
    double step = 1.0 / (double)num_steps;
    double sum = 0.0;
    double start_t = 0.0, end_t = 0.0;

#ifdef _OPENMP
    start_t = omp_get_wtime();
#endif

    // 3) parallel + single structure
    // Only ONE thread (single) creates tasks.
    // Other threads execute the tasks → natural load balancing.
    #pragma omp parallel
    {
        #pragma omp single
        {
            sum = integrate(0, num_steps, step);
        }
    }

#ifdef _OPENMP
    end_t = omp_get_wtime();
    printf("Time: %f seconds\n", end_t - start_t);
#endif

    double pi = step * sum;
    printf("pi = %.15f\n", pi);
    return 0;
}
