#include <iostream>
#include "math-utils.h"

using namespace std;           // Avoid this in headers!
using learning_cpp::math::add; // Selective using declaration
namespace lc = learning_cpp;   // Alias for convenience (moved here to be used)

int main() {
    // Different ways to use namespaces
    cout << "Using full qualification: " 
         << learning_cpp::math::add(5.0, 3.0) << endl;
    
    cout << "Using alias: " 
         << lc::math::multiply(4.0, 2.0) << endl;
    
    cout << "Using declaration: " 
         << add(1.0, 2.0) << endl;
    
    // Compare with std namespace
    std::cout << "Standard library: " 
              << std::max(10, 20) << std::endl;
              
    // Demonstrate text namespace
    cout << "Formatted number: " 
         << lc::text::format_number(3.14159) << endl;
    
    std::cout << "\nKey Takeaways:\n";
    std::cout << "   • Header/Source Separation: Resource class split across .h and .cpp files\n";
    std::cout << "   • Namespace Organization: Functions properly organized in nested namespaces\n";
    std::cout << "   • CMake Library Creation: Shows how to build and link against custom libraries\n";
    std::cout << "   • Include Management: Proper #pragma once and include ordering\n";

    return 0;
}