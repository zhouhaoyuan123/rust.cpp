#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../include/rustcpp/option.hpp"
#include "../include/rustcpp/result.hpp"
#include "../include/rustcpp/string.hpp"
#include "../include/rustcpp/vec.hpp"
#include "../include/rustcpp/types.hpp"

TEST_CASE("Option tests", "[option]") {
    SECTION("Option::Some") {
        auto opt = rustcpp::Option<int>::Some(42);
        REQUIRE(opt.is_some());
        REQUIRE_FALSE(opt.is_none());
        REQUIRE(opt.unwrap() == 42);
    }
    
    SECTION("Option::None") {
        auto opt = rustcpp::Option<int>::None();
        REQUIRE(opt.is_none());
        REQUIRE_FALSE(opt.is_some());
        REQUIRE(opt.unwrap_or(10) == 10);
    }
}

TEST_CASE("Result tests", "[result]") {
    SECTION("Result::Ok") {
        auto res = rustcpp::Result<int, std::string>::Ok(42);
        REQUIRE(res.is_ok());
        REQUIRE_FALSE(res.is_err());
        REQUIRE(res.unwrap() == 42);
    }
    
    SECTION("Result::Err") {
        auto res = rustcpp::Result<int, std::string>::Err("error");
        REQUIRE(res.is_err());
        REQUIRE_FALSE(res.is_ok());
        REQUIRE(res.unwrap_or(10) == 10);
    }
}

TEST_CASE("String tests", "[string]") {
    SECTION("Basic string operations") {
        // Using string literal operator
        auto s = "hello"_s;
        REQUIRE_FALSE(s.is_empty());
        REQUIRE(s.len() == 5);
        
        // String concatenation
        s += " world"_s;
        REQUIRE(s.len() == 11);
        REQUIRE(s.as_str() == "hello world");
        
        // Direct string comparison
        REQUIRE(s == "hello world"_s);
    }
    
    SECTION("String operations and conversions") {
        rustcpp::String s1 = "Hello"_s;
        rustcpp::String s2 = " World"_s;
        
        // Operator +
        auto s3 = s1 + s2;
        REQUIRE(s3 == "Hello World"_s);
        
        // Implicit conversion to std::string
        std::string std_str = s3;
        REQUIRE(std_str == "Hello World");
        
        // Assignment from literal
        s1 = "Changed";
        REQUIRE(s1 == "Changed"_s);
    }
    
    SECTION("Split operation") {
        rustcpp::String text = "hello world"_s;
        auto split_result = text.split_once(' ');
        REQUIRE(split_result.is_ok());
        REQUIRE(split_result.unwrap() == "hello"_s);
    }
}

TEST_CASE("Vec tests", "[vec]") {
    rustcpp::Vec<int> vec;
    REQUIRE(vec.is_empty());
    
    vec.push(1);
    vec.push(2);
    vec.push(3);
    
    REQUIRE(vec.len() == 3);
    REQUIRE(vec.at(0) == 1);
    
    auto popped = vec.pop();
    REQUIRE(popped.is_some());
    REQUIRE(popped.unwrap() == 3);
    REQUIRE(vec.len() == 2);
}
