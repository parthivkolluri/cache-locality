# Cache Locality Explorer

A C++ project exploring how memory access patterns affect CPU performance through cache locality and multithreading.

## Overview

This project compares three ways of traversing a large matrix:

1. **Row-wise traversal** – accesses elements sequentially across rows.
2. **Column-wise traversal** – accesses elements across columns, resulting in less cache-friendly memory access.
3. **Multithreaded traversal** – divides row-wise work among four threads.

## Concepts Demonstrated

### 1. Cache Locality

CPUs transfer memory in cache lines. Accessing nearby memory locations makes better use of these transfers.

```cpp
// Row-wise: cache-friendly
for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
        sum += matrix[i * N + j];

// Column-wise: less cache-friendly
for (int j = 0; j < N; j++)
    for (int i = 0; i < N; i++)
        sum += matrix[i * N + j];
```

### 2. Multithreading

The matrix rows are divided among four threads to perform calculations concurrently.

```cpp
thread t1(worker, 0, N / 4);
thread t2(worker, N / 4, N / 2);
thread t3(worker, N / 2, 3 * N / 4);
thread t4(worker, 3 * N / 4, N);

t1.join();
t2.join();
t3.join();
t4.join();
```

##Benchmarking

- Matrix dimensions: 4096 × 4096
- Matrix size: 64 MiB
- Threads: 4
- Runs: 5
- Reports the best execution time.

## Benchmark Results
  CPU CACHE & PARALLEL PERFORMANCE EXPLORER

  Matrix: 4096 x 4096
  Matrix size: 64.000 MiB

  Sequential row-wise:    48.141 ms
  Sequential column-wise: 71.019 ms
  Parallel row-wise (4 threads): 22.882 ms

  Column traversal slowdown: 1.475x
  Parallel speedup: 2.104x

  Row sum:      830471520
  Column sum:   830471520
  Parallel sum: 830471520
  Same result


## Tech-

- C++17
- STL (`vector`, `thread`, `chrono`)
- CPU cache and memory hierarchy


## Project-

This project demonstrates how memory access patterns influence execution time and how multithreading can distribute computational work across CPU threads.

^hardware cache misses are not directly measured^
