
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>
#include <thread>

using namespace std;
using namespace chrono;

constexpr size_t N = 4096;
constexpr int RUNS = 5;
constexpr int THREADS = 4;

volatile uint64_t resultSink = 0;

template <typename Function>
double benchmark(Function operation, uint64_t& checksum) {
    double bestTime = 1e100;

    for (int run = 0; run < RUNS; ++run) {
        auto start = steady_clock::now();

        checksum = operation();

        auto end = steady_clock::now();

        double elapsed =
            duration<double, milli>(end - start).count();

        if (elapsed < bestTime) {
            bestTime = elapsed;
        }
    }

    return bestTime;
}

int main() {
    vector<uint32_t> matrix(N * N);

    // Initialize matrix outside benchmark.
    for (size_t i = 0; i < matrix.size(); ++i) {
        matrix[i] = static_cast<uint32_t>(i % 100);
    }

    // 1. Sequential row-wise traversal
    auto rowWise = [&]() -> uint64_t {
        uint64_t sum = 0;

        for (size_t r = 0; r < N; ++r) {
            for (size_t c = 0; c < N; ++c) {
                sum += matrix[r * N + c];
            }
        }

        return sum;
    };

    // 2. Sequential column-wise traversal
    auto columnWise = [&]() -> uint64_t {
        uint64_t sum = 0;

        for (size_t c = 0; c < N; ++c) {
            for (size_t r = 0; r < N; ++r) {
                sum += matrix[r * N + c];
            }
        }

        return sum;
    };

    // 3. Multithreaded row-wise traversal
    auto parallelRowWise = [&]() -> uint64_t {
        vector<thread> workers;
        vector<uint64_t> partialSums(THREADS, 0);

        size_t rowsPerThread = N / THREADS;

        for (int t = 0; t < THREADS; ++t) {
            size_t startRow = t * rowsPerThread;

            size_t endRow = (t == THREADS - 1)
                            ? N
                            : startRow + rowsPerThread;

            workers.emplace_back([&, t, startRow, endRow]() {
                uint64_t sum = 0;

                for (size_t r = startRow; r < endRow; ++r) {
                    for (size_t c = 0; c < N; ++c) {
                        sum += matrix[r * N + c];
                    }
                }

                partialSums[t] = sum;
            });
        }

        for (auto& worker : workers) {
            worker.join();
        }

        uint64_t total = 0;

        for (uint64_t value : partialSums) {
            total += value;
        }

        return total;
    };

    uint64_t rowSum = 0;
    uint64_t columnSum = 0;
    uint64_t parallelSum = 0;

    double rowTime = benchmark(rowWise, rowSum);
    double columnTime = benchmark(columnWise, columnSum);
    double parallelTime = benchmark(parallelRowWise, parallelSum);

    resultSink = rowSum ^ columnSum ^ parallelSum;

    cout << fixed << setprecision(3);

    cout << "CPU CACHE & PARALLEL PERFORMANCE EXPLORER\n\n";

    cout << "Matrix: " << N << " x " << N << '\n';

    cout << "Matrix size: "
         << (matrix.size() * sizeof(uint32_t)) / (1024.0 * 1024.0)
         << " MiB\n\n";

    cout << "Sequential row-wise:    " << rowTime << " ms\n";
    cout << "Sequential column-wise: " << columnTime << " ms\n";
    cout << "Parallel row-wise (" << THREADS << " threads): "
         << parallelTime << " ms\n\n";

    cout << "Column traversal slowdown: "
         << columnTime / rowTime << "x\n";

    cout << "Parallel speedup: "
         << rowTime / parallelTime << "x\n\n";

    cout << "Row sum:      " << rowSum << '\n';
    cout << "Column sum:   " << columnSum << '\n';
    cout << "Parallel sum: " << parallelSum << '\n';

    if (rowSum == columnSum && rowSum == parallelSum) {
        cout << "\nSame result\n";
    } else {
        cout << "\nNOPE!\n";
    }

    return 0;
}
