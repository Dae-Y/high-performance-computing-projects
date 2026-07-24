
# Parallelizable Loops Summary & Gaussian Elimination Example

## What makes a loop parallelizable?

### **Parallelizable**
- Number of iterations known at loop entry  
- Iterations are independent  
- No data dependence  
- Loop order does not affect correctness  

### **Not Parallelizable**
- Conditional loops (`while`, unpredictable termination)  
- Iterator-based loops (e.g., `std::list` traversal)  
- Iterations depend on previous iterations  
- Data dependence exists  



## Example: Gaussian Elimination (No Pivoting)

We examine the loop structure:

```cpp
for (auto i = 0; i < N; i++) {
    for (auto j = i; j < N; j++) {
        double ratio = A[j][i] / A[i][i];
        for (auto k = i; k < N; k++) {
            A[j][k] -= ratio * A[i][k];
            b[j] -= ratio * b[i];
        }
    }
}
```

### **Loop-by-loop analysis**

| Loop | Parallelizable? | Reason |
|------|------------------|--------|
| `i` (outermost) | No | Each step depends on previous elimination step |
| `j` (middle) | Yes | Each row elimination is independent |
| `k` (inner) | Yes | Each element update is independent |



## Best Parallelization Strategy

### **Option A — Parallelize the `j` loop (recommended)**

```cpp
for (auto i = 0; i < N; i++) {
    #pragma omp parallel for default(none) shared(A, b, N, i)
    for (auto j = i; j < N; j++) {
        double ratio = A[j][i] / A[i][i];
        for (auto k = i; k < N; k++) {
            A[j][k] -= ratio * A[i][k];
            b[j] -= ratio * b[i];
        }
    }
}
```

### **Option B — Parallelize the `k` loop (not efficient)**  
Work per thread is too small → overhead dominates.


# Fully Working Minimal Example (C++ + OpenMP)

### **gauss_omp.cpp**
```cpp
#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    const int N = 4;
    double A[N][N] = {
        {2, 1, -1, -3},
        {-3, -1, 2, -1},
        {-2, 1, 2, -3},
        {1, 2, 3, -1}
    };
    double b[N] = {8, -11, -3, 4};

    for (int i = 0; i < N; i++) {
        #pragma omp parallel for default(none) shared(A, b, N, i)
        for (int j = i + 1; j < N; j++) {
            double ratio = A[j][i] / A[i][i];
            for (int k = i; k < N; k++) {
                A[j][k] -= ratio * A[i][k];
            }
            b[j] -= ratio * b[i];
        }
    }

    // Back substitution
    double x[N];
    for (int i = N - 1; i >= 0; i--) {
        x[i] = b[i];
        for (int j = i + 1; j < N; j++) {
            x[i] -= A[i][j] * x[j];
        }
        x[i] /= A[i][i];
    }

    std::cout << "Solution: ";
    for (int i = 0; i < N; i++) std::cout << x[i] << " ";
    std::cout << "\n";
}
```

### **Compile**
```bash
g++ -O3 -fopenmp gauss_omp.cpp -o gauss_omp
```

### **Run**
```bash
OMP_NUM_THREADS=4 ./gauss_omp
```
