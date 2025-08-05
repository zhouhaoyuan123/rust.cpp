#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../include/rustcpp/option.hpp"
#include "../include/rustcpp/result.hpp"
#include "../include/rustcpp/string.hpp"
#include "../include/rustcpp/vec.hpp"
#include "../include/rustcpp/types.hpp"

using namespace rustcpp;

TEST_CASE("Basic type usage", "[types]") {
    SECTION("Integer type construction and operations") {
        Int a(42);
        Int b(10);
        
        // Same type operations are allowed
        auto c = a + b;
        REQUIRE(c.value() == 52);
        
        // Different type operations cause compile-time error
        // This would not compile:
        // Long x(100);
        // auto result = a + x;
    }
    
    SECTION("Type conversions") {
        Int small(42);
        
        // Safe conversion to larger type
        auto result = try_from<i64>(small.value());
        REQUIRE(result.is_ok());
        REQUIRE(result.unwrap() == 42);
        
        // Unsafe conversion that would overflow
        i64 big = std::numeric_limits<i64>::max();
        auto overflow_result = try_from<i32>(big);
        REQUIRE(overflow_result.is_err());
    }
}

TEST_CASE("Advanced type safety", "[types]") {
    SECTION("Type aliases") {
        i32 raw_int = 42;
        Int safe_int(raw_int);
        
        REQUIRE(safe_int.value() == 42);
    }
    
    SECTION("Size checking") {
        REQUIRE(sizeof(i8) == 1);
        REQUIRE(sizeof(i16) == 2);
        REQUIRE(sizeof(i32) == 4);
        REQUIRE(sizeof(i64) == 8);
    }
}
