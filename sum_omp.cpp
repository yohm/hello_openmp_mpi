#include <chrono>
#include <cstdlib>
#include <iostream>
#include <omp.h>

int main(int argc, char** argv) {
    long long N = 1000000000LL;
    if (argc > 1) {
        N = std::strtoll(argv[1], nullptr, 10);
    }
    long long sum = 0;
    const long long salt = static_cast<long long>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count()) | 1LL;

    auto start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; ++i) {
        sum += (i ^ salt);
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;

    std::cout << "Sum: " << sum << std::endl;
    std::cout << "Time: " << diff.count() << " s\n";
}
