#include <iostream>
#include <chrono>
#include <omp.h>

int main() {
    const long long N = 1e9;
    long long sum = 0;

    auto start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; ++i) {
        sum += i;
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;

    std::cout << "Sum: " << sum << std::endl;
    std::cout << "Time: " << diff.count() << " s\n";
}
