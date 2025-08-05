# RustCPP Library

A modern C++ library that implements Rust-like functionality, providing similar safety guarantees and ergonomics.

## Features

- `Option<T>`: Similar to Rust's Option type for handling nullable values
- `Result<T, E>`: Error handling type similar to Rust's Result
- `String`: A string type with Rust-like functionality
- `Vec<T>`: A dynamic array implementation similar to Rust's Vec
- `Int`: `int`
- `Long`: `long long`

## Requirements

- C++20 compatible compiler (g++ with -std=c++2a support)

## Building and Testing

```bash
# Compile and run tests
g++ -std=c++2a -I. tests/main.cpp -o tests/test_runner
./tests/test_runner
```

## Usage

Include the necessary headers (adjust paths according to your project structure):
 
```cpp
#include "include/rustcpp/option.hpp"
#include "include/rustcpp/result.hpp"
#include "include/rustcpp/string.hpp"
#include "include/rustcpp/vec.hpp"

using namespace rustcpp;
```

## License

MIT License and BSL License (for tests)
