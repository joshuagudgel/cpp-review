#pragma once
#include <iostream>
#include <string>  // Required for std::string

namespace learning_cpp {
    namespace math {
        double add(double a, double b);
        double multiply(double a, double b);
        
        class Calculator {
        public:
            double calculate(double x, double y);
        };
    }
    
    namespace text {
        std::string format_number(double value);
    }
}