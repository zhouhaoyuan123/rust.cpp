# RustCPP Library

A modern C++ library that implements Rust-like functionality, providing similar safety guarantees and ergonomics.

## Features

- `Option<T>`: Similar to Rust's Option type for handling nullable values
- `Result<T, E>`: Error handling type similar to Rust's Result
- `String`: A string type with Rust-like functionality and string literal support (`"text"_s`)
- `Vec<T>`: A dynamic array implementation similar to Rust's Vec
- `Int`: Safe integer type with overflow checking
- `Long`: Safe long long type with overflow checking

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
#include "include/rustcpp/types.hpp"

using namespace rustcpp;

// Example usage:
String str = "Hello"_s;  // Using string literal
str += " World"_s;       // String concatenation

Int safe_int = 42;       // Safe integer type
i64 value = safe_int;    // Implicit conversion

try {
    Int result = Int::from(std::numeric_limits<i64>::max());  // Will throw on overflow
} catch (const NumericOverflowError& e) {
    // Handle overflow
}
```

## License

MIT License and BSL License (for tests)
