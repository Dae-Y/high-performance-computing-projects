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

