#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <memory>

// Large class to demonstrate copy costs
class LargeData {
private:
    std::vector<int> data;
    std::string description;
    
public:
    LargeData(const std::string& desc, size_t size) 
        : description(desc), data(size, 42) {
        std::cout << "Constructing " << description 
                  << " with " << size << " elements" << std::endl;
    }
    
    // Copy constructor - expensive!
    LargeData(const LargeData& other) 
        : description(other.description + "_copy"), data(other.data) {
        std::cout << "EXPENSIVE COPY of " << other.description 
                  << " (" << data.size() << " elements)" << std::endl;
    }
    
    const std::string& getDescription() const { return description; }
    size_t getSize() const { return data.size(); }
    
    void processData() const {
        // Simulate some work
        volatile int sum = 0;
        for (size_t i = 0; i < std::min(data.size(), size_t(1000)); ++i) {
            sum += data[i];
        }
    }
};

// BAD: Pass by value - creates expensive copies
void process_by_value(LargeData obj) {  // Copy made here!
    std::cout << "Processing " << obj.getDescription() 
              << " (passed by value)" << std::endl;
    obj.processData();
}

// GOOD: Pass by const reference - no copy
void process_by_const_reference(const LargeData& obj) {  // No copy!
    std::cout << "Processing " << obj.getDescription() 
              << " (passed by const reference)" << std::endl;
    obj.processData();
}

// When to use pointers vs references
void process_by_pointer(const LargeData* obj) {
    if (obj) {  // Null check needed
        std::cout << "Processing " << obj->getDescription() 
                  << " (passed by pointer)" << std::endl;
        obj->processData();
    }
}

// Reference vs Pointer comparison
void reference_vs_pointer_demo() {
    std::cout << "\n=== References vs Pointers ===\n";
    
    LargeData data("RefVsPtr", 1000);
    
    // References: Cannot be null, cannot be reassigned
    const LargeData& ref = data;  // Always valid
    std::cout << "Reference always refers to: " << ref.getDescription() << std::endl;
    
    // Pointers: Can be null, can be reassigned
    const LargeData* ptr = &data;
    if (ptr) {  // Need to check
        std::cout << "Pointer points to: " << ptr->getDescription() << std::endl;
    }
    
    ptr = nullptr;  // Can be reassigned
    if (!ptr) {
        std::cout << "Pointer is now null" << std::endl;
    }
}

// Performance timing helper
template<typename Func>
void time_function(const std::string& description, Func&& func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << description << ": " << duration.count() << " microseconds" << std::endl;
}

void performance_comparison() {
    std::cout << "\n=== Performance Comparison ===\n";
    
    LargeData large_obj("PerformanceTest", 100000);  // Large object
    
    std::cout << "\nRunning performance tests...\n";
    
    // Test pass by value (slow - makes copies)
    time_function("Pass by value (with copy)", [&]() {
        for (int i = 0; i < 10; ++i) {
            process_by_value(large_obj);  // Expensive copy each time!
        }
    });
    
    // Test pass by const reference (fast - no copies)
    time_function("Pass by const reference (no copy)", [&]() {
        for (int i = 0; i < 10; ++i) {
            process_by_const_reference(large_obj);  // No copy!
        }
    });
    
    // Test pass by pointer (fast - no copies)
    time_function("Pass by pointer (no copy)", [&]() {
        for (int i = 0; i < 10; ++i) {
            process_by_pointer(&large_obj);  // No copy!
        }
    });
}

void when_to_use_what() {
    std::cout << "\n=== When to Use What ===\n";
    
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    
    // 1. Small types: Pass by value (int, float, char, etc.)
    auto process_small = [](int value) {  // Copy is cheap
        return value * 2;
    };
    
    std::cout << "Small types (pass by value): " << process_small(42) << std::endl;
    
    // 2. Large types you don't modify: const T&
    auto process_large_readonly = [](const std::vector<int>& vec) {  // No copy, can't modify
        std::cout << "Vector size: " << vec.size() << std::endl;
    };
    
    process_large_readonly(numbers);
    
    // 3. Large types you need to modify: T&
    auto process_large_modify = [](std::vector<int>& vec) {  // No copy, can modify
        vec.push_back(6);
        std::cout << "Added element, new size: " << vec.size() << std::endl;
    };
    
    process_large_modify(numbers);
    
    // 4. Optional parameters or polymorphism: T*
    auto process_optional = [](const std::vector<int>* vec) {  // Can be null
        if (vec) {
            std::cout << "Optional vector size: " << vec->size() << std::endl;
        } else {
            std::cout << "No vector provided" << std::endl;
        }
    };
    
    process_optional(&numbers);
    process_optional(nullptr);
}

int main() {
    std::cout << "References Demo: Avoiding Unnecessary Copies\n";
    std::cout << "═════════════════════════════════════════════════\n";
    
    reference_vs_pointer_demo();
    performance_comparison();
    when_to_use_what();
    
    std::cout << "\nKey Takeaways:\n";
    std::cout << "   • Use const T& for large objects you don't modify\n";
    std::cout << "   • Use T& for large objects you need to modify\n";
    std::cout << "   • Use T* when the parameter might be null\n";
    std::cout << "   • Pass small types (int, float) by value\n";
    std::cout << "   • References are safer than pointers (can't be null)\n";
    
    return 0;
}
