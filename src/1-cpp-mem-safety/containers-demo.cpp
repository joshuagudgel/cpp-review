#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <cstring>  // for C-style string functions

void dangerous_c_arrays() {
    std::cout << "\n=== C-Style Arrays (DANGEROUS) ===\n";
    
    // Fixed size, no bounds checking
    int c_array[5] = {1, 2, 3, 4, 5};
    
    std::cout << "C-array size: " << sizeof(c_array)/sizeof(int) << " (only works in declaring scope)\n";
    
    // Dangerous: No bounds checking
    // c_array[10] = 999;  // Buffer overflow! Undefined behavior!
    
    std::cout << "No bounds checking - c_array[10] would be undefined behavior!\n";
    
    // C-style strings are even worse
    char c_string[20];
    strcpy(c_string, "Hello");  // No length checking!
    std::cout << "C-string: " << c_string << std::endl;
    
    // strcat(c_string, " this is a very long string");  // Buffer overflow!
    std::cout << "C-strings are prone to buffer overflows!\n";
}

void modern_vector_demo() {
    std::cout << "\n=== std::vector (SAFE & DYNAMIC) ===\n";
    
    // Dynamic sizing, automatic memory management
    std::vector<int> vec = {1, 2, 3, 4, 5};
    
    std::cout << "Vector size: " << vec.size() << std::endl;
    std::cout << "Capacity: " << vec.capacity() << std::endl;
    
    // Dynamic growth
    vec.push_back(6);
    vec.push_back(7);
    
    std::cout << "After adding elements - Size: " << vec.size() 
              << ", Capacity: " << vec.capacity() << std::endl;
    
    // Safe access with bounds checking
    try {
        std::cout << "Safe access vec.at(2): " << vec.at(2) << std::endl;
        // vec.at(100);  // Would throw std::out_of_range
    } catch (const std::out_of_range& e) {
        std::cout << "Bounds checking caught error: " << e.what() << std::endl;
    }
    
    // Fast access (like C arrays) when you know bounds are safe
    std::cout << "Fast access vec[4]: " << vec[4] << std::endl;
    
    // Range-based for loops (modern C++)
    std::cout << "All elements: ";
    for (const auto& element : vec) {
        std::cout << element << " ";
    }
    std::cout << std::endl;
}

void modern_string_demo() {
    std::cout << "\n=== std::string (SAFE & CONVENIENT) ===\n";
    
    // Automatic memory management
    std::string modern_str = "Hello";
    
    std::cout << "String length: " << modern_str.length() << std::endl;
    std::cout << "String capacity: " << modern_str.capacity() << std::endl;
    
    // Safe concatenation
    modern_str += " World";
    modern_str += "! This can be as long as we want without worrying about buffer overflows.";
    
    std::cout << "After concatenation: " << modern_str << std::endl;
    std::cout << "New length: " << modern_str.length() << std::endl;
    
    // Safe substring operations
    std::string substr = modern_str.substr(0, 11);  // "Hello World"
    std::cout << "Substring: " << substr << std::endl;
    
    // Safe character access
    try {
        std::cout << "Character at position 6: '" << modern_str.at(6) << "'" << std::endl;
        // modern_str.at(1000);  // Would throw std::out_of_range
    } catch (const std::out_of_range& e) {
        std::cout << "Bounds checking caught error: " << e.what() << std::endl;
    }
}

void performance_comparison() {
    std::cout << "\n=== Performance & Flexibility ===\n";
    
    // std::array for fixed-size with modern safety
    std::array<int, 5> fixed_array = {10, 20, 30, 40, 50};
    std::cout << "std::array: Fixed size with bounds checking\n";
    std::cout << "Size: " << fixed_array.size() << std::endl;
    
    // Vector for dynamic sizing
    std::vector<int> dynamic_vec;
    dynamic_vec.reserve(1000);  // Pre-allocate for performance
    
    for (int i = 0; i < 10; ++i) {
        dynamic_vec.push_back(i * i);
    }
    
    std::cout << "Vector: Dynamic sizing with reserve() for performance\n";
    std::cout << "Size: " << dynamic_vec.size() 
              << ", Capacity: " << dynamic_vec.capacity() << std::endl;
}

int main() {
    std::cout << "Modern Containers Demo: Safe Alternatives to C Arrays\n";
    std::cout << "═══════════════════════════════════════════════════════════\n";
    
    dangerous_c_arrays();
    modern_vector_demo();
    modern_string_demo();
    performance_comparison();
    
    std::cout << "\nKey Takeaways:\n";
    std::cout << "   • std::vector instead of int arr[] - dynamic, safe, modern\n";
    std::cout << "   • std::string instead of char* - automatic memory management\n";
    std::cout << "   • std::array for fixed-size arrays with safety\n";
    std::cout << "   • Use .at() for bounds-checked access, [] for performance\n";
    std::cout << "   • Range-based for loops for cleaner iteration\n";
    
    return 0;
}
