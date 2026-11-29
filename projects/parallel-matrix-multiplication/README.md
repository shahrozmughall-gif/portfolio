# Parallel Matrix Multiplication (C++ threads)

**Course:** Parallel and Distributed Computing

Multiplies two N x N matrices twice, once sequentially and once with `std::thread`, then compares the time and checks both results are identical.

## How it works
- Matrix rows are divided between threads (each thread computes its own block of rows of the result).
- Every thread writes to different cells of `C`, so no locks or mutexes are needed and there are no race conditions.
- The program reports speedup (`sequential time / parallel time`) and efficiency (`speedup / threads`).

## Build and run
```
g++ -O2 -std=c++17 -pthread matmul.cpp -o matmul
./matmul 800 4        # matrix size 800, 4 threads
```

## Sample result
Test run on a 2-core machine, N = 800 (timings vary from run to run, so run it on your own machine and record your numbers):

| Threads | Typical speedup |
|---------|-----------------|
| 1       | about 1.0x      |
| 2       | about 1.9x      |
| 4       | about 1.8x (only 2 physical cores, so no further gain) |

Speedup stops growing once the thread count exceeds the number of CPU cores.
