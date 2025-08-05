#pragma once
#include <cstdint>
#include "result.hpp"
#include <type_traits>
#include <limits>

namespace rustcpp {

// Integer type aliases
using i8 = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;
using isize = ptrdiff_t;

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using usize = size_t;

// Type conversion result
template<typename To>
class TryFromError {
public:
    enum class ErrorKind {
        Overflow,
        InvalidValue
    };

    TryFromError(ErrorKind kind) : kind_(kind) {}
    
    const char* what() const noexcept {
        switch(kind_) {
            case ErrorKind::Overflow: return "numeric overflow";
            case ErrorKind::InvalidValue: return "invalid value for type";
            default: return "unknown conversion error";
        }
    }

private:
    ErrorKind kind_;
};

// Safe conversion traits
template<typename To, typename From>
struct TryFrom {
    static Result<To, TryFromError<To>> convert(From value) {
        if constexpr (std::is_integral_v<From> && std::is_integral_v<To>) {
            // Check if value fits in target type
            if constexpr (sizeof(From) > sizeof(To)) {
                if (value > std::numeric_limits<To>::max() || 
                    value < std::numeric_limits<To>::min()) {
                    return Result<To, TryFromError<To>>::Err(
                        TryFromError<To>(TryFromError<To>::ErrorKind::Overflow)
                    );
                }
            }
            return Result<To, TryFromError<To>>::Ok(static_cast<To>(value));
        }
        // Add more type conversion rules as needed
        return Result<To, TryFromError<To>>::Err(
            TryFromError<To>(TryFromError<To>::ErrorKind::InvalidValue)
        );
    }
};

// Helper functions for safe conversion
template<typename To, typename From>
Result<To, TryFromError<To>> try_from(From value) {
    return TryFrom<To, From>::convert(value);
}

// Type checking at compile time
template<typename T, typename U>
struct TypeEqual {
    static constexpr bool value = std::is_same_v<T, U>;
};

template<typename T, typename U>
inline constexpr bool type_equal_v = TypeEqual<T, U>::value;

// Type mismatch error at compile time
template<typename T, typename U>
struct TypeMismatch {
    static_assert(type_equal_v<T, U>, "Type mismatch: operations between different types are not allowed");
};

// Arithmetic operations with type checking
class NumericOverflowError : public std::runtime_error {
public:
    NumericOverflowError() : std::runtime_error("Numeric overflow occurred") {}
};

template<typename T>
class NumericType {
    T value_;

    template<typename U>
    static bool would_overflow(U value) {
        return value > std::numeric_limits<T>::max() || 
               value < std::numeric_limits<T>::min();
    }

    template<typename U>
    static T check_overflow(U value) {
        if (would_overflow<U>(value)) {
            throw NumericOverflowError();
        }
        return static_cast<T>(value);
    }

public:
    // Base constructor for same type
    constexpr NumericType(T val) : value_(val) {}
    
    // Constructor for different types
    template<typename U, 
             typename = std::enable_if_t<!std::is_same_v<T, U>>,
             typename = std::enable_if_t<std::is_arithmetic_v<U>>>
    constexpr NumericType(U val) : value_(check_overflow<U>(val)) {
        static_assert(sizeof(U) <= sizeof(T), 
                     "Implicit conversion from larger types is not allowed");
    }
    
    // Explicit constructor for any type
    template<typename U>
    static NumericType<T> from(U val) {
        return NumericType<T>(check_overflow<U>(val));
    }

    // Allow implicit conversion to the underlying type
    operator T() const { return value_; }

    // Only allow operations between same types
    template<typename U>
    NumericType<T> operator+(const NumericType<U>& other) const {
        TypeMismatch<T, U>();
        return NumericType<T>(check_overflow<T>(value_ + other.value_));
    }

    template<typename U>
    NumericType<T> operator-(const NumericType<U>& other) const {
        TypeMismatch<T, U>();
        return NumericType<T>(check_overflow<T>(value_ - other.value_));
    }

    template<typename U>
    NumericType<T> operator*(const NumericType<U>& other) const {
        TypeMismatch<T, U>();
        return NumericType<T>(check_overflow<T>(value_ * other.value_));
    }

    template<typename U>
    NumericType<T> operator/(const NumericType<U>& other) const {
        TypeMismatch<T, U>();
        if (other.value_ == 0) {
            throw std::runtime_error("Division by zero");
        }
        return NumericType<T>(check_overflow<T>(value_ / other.value_));
    }

    // Keep value() for compatibility
    T value() const { return value_; }
};

// Type aliases for common numeric types
using Int = NumericType<i32>;
using Long = NumericType<i64>;
using LongLong = NumericType<i64>;
using UInt = NumericType<u32>;
using ULong = NumericType<u64>;
using ULongLong = NumericType<u64>;
using Size = NumericType<usize>;

} // namespace rustcpp
