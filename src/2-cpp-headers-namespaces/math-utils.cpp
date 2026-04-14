#include "math-utils.h"
#include <iomanip>
#include <sstream>

namespace learning_cpp {
    namespace math {
        double add(double a, double b) {
            return a + b;
        }
        
        double multiply(double a, double b) {
            return a * b;
        }
        
        double Calculator::calculate(double x, double y) {
            return add(multiply(x, 2.0), y);  // Example: x*2 + y
        }
    }
    
    namespace text {
        std::string format_number(double value) {
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(2) << value;
            return oss.str();
        }
    }
}