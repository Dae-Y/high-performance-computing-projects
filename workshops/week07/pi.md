
# Exercise 1 Calculating the Value of Pi  
*(Serial version — OpenMP will be added in Exercise 2 & 3)*

## Enabling OpenMP (Compiler Flags)

Most compilers support OpenMP, but the flag differs:

| Compiler | Flag |
|---------|------|
| Intel   | `-openmp` |
| PGI     | `-mp` |
| GNU     | `-fopenmp` |
| Cray    | Enabled by default (disable with `-h noomp`) |


## Conditional Compilation with OpenMP

OpenMP pragmas are ignored by compilers when OpenMP is disabled.
But runtime functions like `omp_get_thread_num()` require conditional compilation:

```cpp
#ifdef _OPENMP
#include <omp.h>
#endif

int tid = 0, nthreads = 1, N = 100000;

#ifdef _OPENMP
nthreads = omp_get_max_threads();
#endif

std::vector<float> a(N), b(nthreads);

#pragma omp parallel for default(none) shared(a,b) private(tid) if(nthreads > 1)
for (int i = 0; i < N; i++) {
#ifdef _OPENMP
    tid = omp_get_thread_num();
#endif
    b[tid] += a[i];
}
```



## Running Programs

Typical usage:

```bash
OMP_NUM_THREADS=4 ./myprogram
```

Thread placement experiments:

```bash
time OMP_PROC_BIND=SPREAD ./myprogram
time OMP_PROC_BIND=CLOSE ./myprogram
```



# Exercise 1: Serial Calculation of Pi
*(Source: Tim Mattson, SC08)*

## Algorithm

We approximate π using numerical integration of:

\[
f(x) = \frac{4}{1 + x^2}
\]

Steps:

1. Choose number of rectangles `N`
2. Compute width of each rectangle:

\[
\text{step} = \frac{1}{N}
\]

3. For each rectangle:
   - Evaluate height: \( f(x_i) \)
   - Accumulate sum

4. Final approximation:

\[
\pi \approx \text{step} \cdot \sum f(x_i)
\]



# Fully Working Serial Code (C++)

Pure serial version without OpenMP

```cpp
#include <iostream>
#include <cmath>

int main() {
    long long N = 100000000;   // number of steps
    double step = 1.0 / (double)N;
    double sum = 0.0;

    for (long long i = 0; i < N; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    double pi = step * sum;

    std::cout << "Approximate pi = " << pi << "\n";
    return 0;
}
```



## Compile & Run (Serial)

```bash
g++ -O3 pi_serial.cpp -o pi_serial
./pi_serial
```

