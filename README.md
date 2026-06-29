# C++17 Multi-Threaded Task Pool

A high-performance, custom Thread Pool implemented in modern C++ to manage concurrent execution of tasks without the overhead of continuous thread creation.

## Core Features
* **Efficient Synchronization:** Utilizes `std::mutex` and `std::condition_variable` to safely manage the task queue and prevent race conditions.
* **Smart Thread Lifecycle:** Threads are put to sleep when idle to conserve CPU resources and woke up via notifications when new tasks arrive.
* **Modern C++ Semantics:** Built using `std::future`, `std::packaged_task`, and lambda expressions to handle tasks returning various data types.

## How to Run
Compiled using `clang++` with C++17 standards on macOS:
\`\`\`bash
clang++ -std=c++17 -pthread main.cpp -o pool
./pool
\`\`\`