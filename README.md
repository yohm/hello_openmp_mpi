# hello_openmp_mpi

Minimal C++ example comparing serial summation with an OpenMP-parallel version. Use it to measure timing differences and sanity-check OpenMP setup.

## Files
- `sum.cpp`: serial summation benchmark.
- `sum_omp.cpp`: OpenMP-parallel summation benchmark.
- `sum_mpi.cpp`: MPI-parallel summation benchmark.

## Build
```sh
clang++ -O2 -std=c++17 sum.cpp -o sum.out
clang++ -O2 -std=c++17 -Xpreprocessor -fopenmp \
  -I/opt/homebrew/opt/libomp/include \
  -L/opt/homebrew/opt/libomp/lib -lomp \
  sum_omp.cpp -o sum_omp.out
mpic++ -O2 -std=c++17 sum_mpi.cpp -o sum_mpi.out
```

## Run
```sh
./sum.out 1000000000
OMP_NUM_THREADS=8 ./sum_omp.out 1000000000
mpirun -np 4 ./sum_mpi.out 1000000000
```

## Notes
- OpenMP thread count is controlled via `OMP_NUM_THREADS`.
- For consistent timing, keep compiler flags and thread counts fixed when comparing runs.
- Executables should use the `.out` suffix to match `.gitignore`.
- You can pass `N` as a command-line argument to control the loop size.
- For VS Code IntelliSense (`mpi.h` / OpenMP), run the task `gen: compile_commands` when needed.
