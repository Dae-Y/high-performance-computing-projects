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

