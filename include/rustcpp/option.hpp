#pragma once
#include <memory>
#include <functional>

namespace rustcpp {

template<typename T>
class Option {
public:
    // Constructors
    Option() noexcept : data_(nullptr) {}
    explicit Option(T value) : data_(std::make_unique<T>(std::move(value))) {}
    
    // Static constructors
    static Option<T> Some(T value) {
        return Option<T>(std::move(value));
    }
    
    static Option<T> None() {
        return Option<T>();
    }
    
    // Methods
    bool is_some() const noexcept {
        return data_ != nullptr;
    }
    
    bool is_none() const noexcept {
        return data_ == nullptr;
    }
    
    const T& unwrap() const {
        if (!data_) {
            throw std::runtime_error("Called unwrap on a None value");
        }
        return *data_;
    }
    
    T unwrap_or(T default_value) const {
        if (data_) {
            return *data_;
        }
        return default_value;
    }
    
    template<typename F>
    auto map(F&& f) const -> Option<decltype(f(std::declval<T>()))> {
        if (data_) {
            return Option<decltype(f(std::declval<T>()))>::Some(f(*data_));
        }
        return Option<decltype(f(std::declval<T>()))>::None();
    }

private:
    std::unique_ptr<T> data_;
};

} // namespace rustcpp
