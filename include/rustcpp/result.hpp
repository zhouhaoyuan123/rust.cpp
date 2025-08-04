#pragma once
#include <variant>
#include <stdexcept>

namespace rustcpp {

template<typename T, typename E>
class Result {
public:
    // Constructors
    Result(T value) : data_(std::move(value)) {}
    Result(E error) : data_(std::move(error)) {}
    
    // Static constructors
    static Result<T, E> Ok(T value) {
        return Result<T, E>(std::move(value));
    }
    
    static Result<T, E> Err(E error) {
        return Result<T, E>(std::move(error));
    }
    
    // Methods
    bool is_ok() const {
        return std::holds_alternative<T>(data_);
    }
    
    bool is_err() const {
        return std::holds_alternative<E>(data_);
    }
    
    const T& unwrap() const {
        if (const T* value = std::get_if<T>(&data_)) {
            return *value;
        }
        throw std::runtime_error("Called unwrap on an Err value");
    }
    
    const E& unwrap_err() const {
        if (const E* error = std::get_if<E>(&data_)) {
            return *error;
        }
        throw std::runtime_error("Called unwrap_err on an Ok value");
    }
    
    T unwrap_or(T default_value) const {
        if (const T* value = std::get_if<T>(&data_)) {
            return *value;
        }
        return default_value;
    }
    
    template<typename F>
    auto map(F&& f) const -> Result<decltype(f(std::declval<T>())), E> {
        if (const T* value = std::get_if<T>(&data_)) {
            return Result<decltype(f(std::declval<T>())), E>::Ok(f(*value));
        }
        return Result<decltype(f(std::declval<T>())), E>::Err(std::get<E>(data_));
    }

private:
    std::variant<T, E> data_;
};

} // namespace rustcpp
