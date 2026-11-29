// Parallel Matrix Multiplication using std::thread
// Compares a sequential version with a multi-threaded version and checks both give the same result.
// Build: g++ -O2 -std=c++17 -pthread matmul.cpp -o matmul
// Run:   ./matmul [N] [threads]      e.g. ./matmul 600 4
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <random>
#include <thread>
#include <vector>

using Matrix = std::vector<double>;  // N x N stored row by row

// Multiply rows [rowStart, rowEnd) of A with B and store them in C.
// Each thread gets its own range of rows, so no two threads write to the same cell (no locks needed).
void multiplyRows(const Matrix& A, const Matrix& B, Matrix& C, int N, int rowStart, int rowEnd) {
    for (int i = rowStart; i < rowEnd; ++i) {
        for (int k = 0; k < N; ++k) {
            double a = A[i * N + k];
            for (int j = 0; j < N; ++j) {
                C[i * N + j] += a * B[k * N + j];
            }
        }
    }
}

double runSequential(const Matrix& A, const Matrix& B, Matrix& C, int N) {
    auto t0 = std::chrono::steady_clock::now();
    multiplyRows(A, B, C, N, 0, N);
    auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(t1 - t0).count();
}

double runParallel(const Matrix& A, const Matrix& B, Matrix& C, int N, int numThreads) {
    auto t0 = std::chrono::steady_clock::now();
    std::vector<std::thread> workers;
    int rowsPerThread = N / numThreads;
    int extra = N % numThreads;  // first 'extra' threads take one more row
    int start = 0;
    for (int t = 0; t < numThreads; ++t) {
        int end = start + rowsPerThread + (t < extra ? 1 : 0);
        workers.emplace_back(multiplyRows, std::cref(A), std::cref(B), std::ref(C), N, start, end);
        start = end;
    }
    for (auto& w : workers) w.join();
    auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(t1 - t0).count();
}

int main(int argc, char** argv) {
    int N = argc > 1 ? std::atoi(argv[1]) : 500;
    int threads = argc > 2 ? std::atoi(argv[2]) : (int)std::thread::hardware_concurrency();
    if (N <= 0 || threads <= 0) {
        std::cerr << "Usage: " << argv[0] << " [N] [threads]\n";
        return 1;
    }

    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    Matrix A(N * N), B(N * N), Cseq(N * N, 0.0), Cpar(N * N, 0.0);
    for (auto& x : A) x = dist(gen);
    for (auto& x : B) x = dist(gen);

    double tSeq = runSequential(A, B, Cseq, N);
    double tPar = runParallel(A, B, Cpar, N, threads);

    double maxDiff = 0.0;
    for (int i = 0; i < N * N; ++i) maxDiff = std::max(maxDiff, std::fabs(Cseq[i] - Cpar[i]));

    std::cout << "Matrix size   : " << N << " x " << N << "\n";
    std::cout << "Threads used  : " << threads << "\n";
    std::cout << "Sequential    : " << tSeq << " s\n";
    std::cout << "Parallel      : " << tPar << " s\n";
    std::cout << "Speedup       : " << tSeq / tPar << "x\n";
    std::cout << "Efficiency    : " << (tSeq / tPar) / threads * 100.0 << " %\n";
    std::cout << "Results match : " << (maxDiff < 1e-9 ? "YES" : "NO") << " (max diff " << maxDiff << ")\n";
    return maxDiff < 1e-9 ? 0 : 2;
}
