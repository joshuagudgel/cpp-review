#include <iostream>
#include <memory>
#include <fstream>

// RAII Demo: Resources are automatically managed
class FileManager {
private:
    std::string filename;
    std::ofstream file;
    
public:
    // Constructor: Acquire resource
    FileManager(const std::string& name) : filename(name), file(name) {
        if (file.is_open()) {
            std::cout << "Resource acquired: " << filename << std::endl;
        } else {
            std::cout << "Failed to acquire resource: " << filename << std::endl;
        }
    }
    
    // Destructor: Release resource automatically
    ~FileManager() {
        if (file.is_open()) {
            file.close();
            std::cout << "Resource released: " << filename << std::endl;
        }
    }
    
    // Use the resource
    void writeData(const std::string& data) {
        if (file.is_open()) {
            file << data << std::endl;
            std::cout << "Wrote: " << data << std::endl;
        }
    }
};

// Bad example: Manual resource management (prone to leaks)
void manual_resource_demo() {
    std::cout << "\n=== Manual Resource Management (BAD) ===\n";
    
    int* raw_ptr = new int(42);  // Manual allocation
    std::cout << "Manually allocated value: " << *raw_ptr << std::endl;
    
    // If an exception happens here, memory leaks!
    // delete raw_ptr;  // Easy to forget!
    std::cout << "Memory might leak if exception occurs!\n";
}

// Good example: RAII handles everything automatically
void raii_demo() {
    std::cout << "\n=== RAII Resource Management (GOOD) ===\n";
    
    // Resource acquired in constructor, released in destructor
    {
        FileManager fm("./assets/text/example.txt");
        fm.writeData("Hello RAII!");
        fm.writeData("Resources managed automatically");
        
        // Even if exception occurs, destructor will run
        std::cout << "Object goes out of scope...\n";
    } // Destructor automatically called here
    
    std::cout << "Resource automatically cleaned up!\n";
}

int main() {
    std::cout << "RAII Demo: Resource Acquisition Is Initialization\n";
    std::cout << "═════════════════════════════════════════════════\n";
    
    manual_resource_demo();
    raii_demo();
    
    std::cout << "\nKey Takeaway: With RAII, cleanup happens automatically!\n";
    std::cout << "   No manual resource management needed.\n";
    
    return 0;
}
