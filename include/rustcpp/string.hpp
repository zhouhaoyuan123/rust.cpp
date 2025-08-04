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

} // namespace rustcpp
