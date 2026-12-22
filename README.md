# ThreadPool

A simple C++ thread pool library built with CMake.

## Features

- Create a thread pool with a configurable number of worker threads.
- Submit tasks with arbitrary arguments using `enqueue()`.
- Support for functions, lambdas, and function objects.
- Retrieve task results using `std::future`.
- Exception handling through `std::packaged_task` and `std::future`.
- Automatic shutdown and graceful completion of queued tasks.

## Requirements

- C++20 compatible compiler.
- CMake 3.16 or later.

## Project Structure

```text
ThreadPool/
├── examples/
├── include/
│   └── ThreadPool/
│       └── ThreadPool.h
├── src/
│   └── ThreadPool.cpp
├── tests/
├── CMakeLists.txt
└── README.md

```

## Build Instructions

Clone the repository:

```bash
git clone <repository-url>
cd ThreadPool
```

Configure the project:

```bash
cmake -S . -B build
```

Build the library and example:

```bash
cmake --build build
```

## Usage

Include the library header:

```cpp
#include <iostream>
#include <ThreadPool/ThreadPool.h>

int main() {
    ThreadPool pool(4);

    auto result = pool.enqueue([](int a, int b) {
        return a + b;
    }, 10, 20);

    std::cout << result.get() << std::endl;

    return 0;
}
```

Output:

```text
30
```

## Exception Handling

Exceptions thrown by submitted tasks are stored in the corresponding `std::future`.

They can be retrieved by calling `get()`:

```cpp
#include <iostream>
#include <stdexcept>
#include <ThreadPool/ThreadPool.h>

int main() {
    ThreadPool pool(4);

    auto result = pool.enqueue([]() {
        throw std::runtime_error("Task failed");
    });

    try {
        result.get();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
```

## Shutdown

When the `ThreadPool` object is destroyed:

- The pool stops accepting new tasks.
- Queued tasks are allowed to finish.
- Worker threads are joined before destruction completes.

## License

This project is licensed under the MIT License.
See the [LICENSE](LICENSE) file for details.
