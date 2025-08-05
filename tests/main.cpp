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
    rustcpp::String s("hello");
    REQUIRE_FALSE(s.is_empty());
    REQUIRE(s.len() == 5);
    
    s.push_str(" world");
    REQUIRE(s.len() == 11);
    REQUIRE(s.as_str() == "hello world");
    
    auto split_result = s.split_once(' ');
    REQUIRE(split_result.is_ok());
    REQUIRE(split_result.unwrap().as_str() == "hello");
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
