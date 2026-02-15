#include <chrono>
#include <cstdlib>
#include <iostream>
#include <mpi.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0;
    int size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long long N = 1000000000LL;
    if (argc > 1) {
        N = std::strtoll(argv[1], nullptr, 10);
    }

    long long salt = 0;
    if (rank == 0) {
        salt = static_cast<long long>(
            std::chrono::high_resolution_clock::now().time_since_epoch().count()) | 1LL;
    }
    MPI_Bcast(&salt, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    const long long chunk = N / size;
    const long long start = rank * chunk;
    const long long end = (rank == size - 1) ? N : start + chunk;

    MPI_Barrier(MPI_COMM_WORLD);
    const double t0 = MPI_Wtime();

    long long local_sum = 0;
    for (long long i = start; i < end; ++i) {
        local_sum += (i ^ salt);
    }

    long long sum = 0;
    MPI_Reduce(&local_sum, &sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    const double t1 = MPI_Wtime();
    if (rank == 0) {
        std::cout << "Sum: " << sum << std::endl;
        std::cout << "Time: " << (t1 - t0) << " s\n";
    }

    MPI_Finalize();
    return 0;
}
