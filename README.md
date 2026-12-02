# C++17 Thread Pool

A simple C++17 thread pool that runs submitted tasks using a fixed number of worker threads. Tasks are stored in a shared queue and processed concurrently.

## Features

- **Worker Threads:** Creates a fixed set of worker threads when the pool is initialized.
- **Task Queue:** Stores submitted tasks in a queue until a worker is available.
- **Thread-Safe Scheduling:** Uses `std::mutex` to protect the task queue.
- **Efficient Waiting:** Uses `std::condition_variable` so idle workers wait for new tasks instead of continuously checking the queue.
- **Graceful Shutdown:** Signals workers to stop and joins them when the pool is destroyed, allowing queued tasks to finish.

## How to Build and Run

Requires a C++17-compatible compiler.

On macOS, from the directory containing `main.cpp`:

```bash
clang++ -std=c++17 -pthread main.cpp -o pool
./pool
