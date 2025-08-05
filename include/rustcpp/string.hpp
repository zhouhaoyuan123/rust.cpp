#pragma once
#include <string>
#include <string_view>
#include "result.hpp"

namespace rustcpp {

class String {
public:
    // Constructors
    String() = default;
    String(const char* s) : data_(s) {}
    String(std::string s) : data_(std::move(s)) {}
    String(const String& other) = default;
    String(String&& other) noexcept = default;
    
    // Assignment operators
    String& operator=(const String& other) = default;
    String& operator=(String&& other) noexcept = default;
    String& operator=(const char* s) { data_ = s; return *this; }
    String& operator=(const std::string& s) { data_ = s; return *this; }
    
    // Implicit conversion to std::string
    operator const std::string&() const & noexcept { return data_; }
    
    // String concatenation
    String operator+(const String& other) const { 
        return String(data_ + other.data_); 
    }
    String& operator+=(const String& other) { 
        data_ += other.data_; 
        return *this; 
    }
    
    // Comparison operators
    bool operator==(const String& other) const { return data_ == other.data_; }
    bool operator!=(const String& other) const { return data_ != other.data_; }
    bool operator<(const String& other) const { return data_ < other.data_; }
    bool operator<=(const String& other) const { return data_ <= other.data_; }
    bool operator>(const String& other) const { return data_ > other.data_; }
    bool operator>=(const String& other) const { return data_ >= other.data_; }
    
    // Methods
    bool is_empty() const noexcept {
        return data_.empty();
    }
    
    size_t len() const noexcept {
        return data_.length();
    }
    
    void push_str(std::string_view s) {
        data_.append(s);
    }
    
    void clear() noexcept {
        data_.clear();
    }
    
    Result<String, std::string> split_once(char delimiter) const {
        auto pos = data_.find(delimiter);
        if (pos == std::string::npos) {
            return Result<String, std::string>::Err("Delimiter not found");
        }
        return Result<String, std::string>::Ok(data_.substr(0, pos));
    }
    
    const std::string& as_str() const noexcept {
        return data_;
    }

private:
    std::string data_;
};

// String literal operator
inline String operator""_s(const char* str, size_t) {
    return String(str);
}

} // namespace rustcpp

// Allow use of the _s literal without namespace
using rustcpp::operator""_s;
