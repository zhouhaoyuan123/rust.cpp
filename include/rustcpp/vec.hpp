#pragma once
#include <vector>
#include <stdexcept>
#include "option.hpp"

namespace rustcpp {

template<typename T>
class Vec {
public:
    // Type aliases
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;
    
    // Constructors
    Vec() = default;
    explicit Vec(size_t capacity) {
        data_.reserve(capacity);
    }
    
    // Methods
    void push(T value) {
        data_.push_back(std::move(value));
    }
    
    Option<T> pop() {
        if (data_.empty()) {
            return Option<T>::None();
        }
        T value = std::move(data_.back());
        data_.pop_back();
        return Option<T>::Some(std::move(value));
    }
    
    bool is_empty() const noexcept {
        return data_.empty();
    }
    
    size_t len() const noexcept {
        return data_.size();
    }
    
    void clear() noexcept {
        data_.clear();
    }
    
    const T& at(size_t index) const {
        if (index >= data_.size()) {
            throw std::out_of_range("Index out of bounds");
        }
        return data_[index];
    }
    
    // Iterators
    iterator begin() { return data_.begin(); }
    iterator end() { return data_.end(); }
    const_iterator begin() const { return data_.begin(); }
    const_iterator end() const { return data_.end(); }

private:
    std::vector<T> data_;
};

} // namespace rustcpp
