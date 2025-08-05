#include "../include/rustcpp/types.hpp"
#include <iostream>

using namespace rustcpp;

int main() {
    // Natural initialization syntax
    Int a = 42;
    Int b = 10;
    
    // Implicit conversion when getting value
    i32 value = a;  // No need for .value()
    std::cout << "Direct value access: " << value << "\n";
    
    // Arithmetic with overflow checking
    try {
        auto c = a + b;
        std::cout << "42 + 10 = " << c << "\n";
        
        // This should work (implicit conversion from smaller type)
        Int d = i16(100);
        std::cout << "Implicit conversion from i16: " << d << "\n";
        
        // This should throw (overflow)
        Int overflow = Int::from(std::numeric_limits<i64>::max());
        std::cout << "This line should not print\n";
    } catch (const NumericOverflowError& e) {
        std::cout << "Overflow caught: " << e.what() << "\n";
    }
    
    // Test safe conversions
    try {
        Long big_num = 1000;
        // Explicit conversion using from()
        Int small_num = Int::from(big_num);
        std::cout << "Explicit conversion successful\n";
    } catch (const NumericOverflowError& e) {
        std::cout << "Conversion overflow caught\n";
    }
    
    // Size verification
    std::cout << "\nType sizes:\n";
    std::cout << "i8: " << sizeof(i8) << " bytes\n";
    std::cout << "i16: " << sizeof(i16) << " bytes\n";
    std::cout << "i32: " << sizeof(i32) << " bytes\n";
    std::cout << "i64: " << sizeof(i64) << " bytes\n";
    
    return 0;
}
