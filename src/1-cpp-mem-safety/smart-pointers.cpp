#include <iostream>
#include <memory>
#include <vector>

// Demo class to show constructor/destructor calls
class Resource {
private:
    std::string name;
    int id;
    
public:
    Resource(const std::string& n, int i) : name(n), id(i) {
        std::cout << "Created " << name << " (ID: " << id << ")" << std::endl;
    }
    
    ~Resource() {
        std::cout << "Destroyed " << name << " (ID: " << id << ")" << std::endl;
    }
    
    void doWork() {
        std::cout << name << " is working..." << std::endl;
    }
    
    const std::string& getName() const { return name; }
};

void dangerous_raw_pointers() {
    std::cout << "\n=== Raw Pointers (DANGEROUS) ===\n";
    
    Resource* raw = new Resource("RawResource", 1);
    raw->doWork();
    
    // Easy to forget delete!
    // delete raw;  // Memory leak if forgotten!
    
    std::cout << "Raw pointer - easy to forget cleanup!\n";
}

void unique_ptr_demo() {
    std::cout << "\n=== std::unique_ptr (Single Ownership) ===\n";
    
    // Automatic memory management
    std::unique_ptr<Resource> unique_res = std::make_unique<Resource>("UniqueResource", 2);
    unique_res->doWork();
    
    // Transfer ownership
    std::unique_ptr<Resource> another = std::move(unique_res);
    // unique_res is now null, another owns the resource
    
    if (!unique_res) {
        std::cout << "Ownership transferred, original pointer is null\n";
    }
    
    another->doWork();
    
    std::cout << "unique_ptr automatically deletes when out of scope\n";
    // Destructor called automatically when 'another' goes out of scope
}

void shared_ptr_demo() {
    std::cout << "\n=== std::shared_ptr (Shared Ownership) ===\n";
    
    {
        std::shared_ptr<Resource> shared1 = std::make_shared<Resource>("SharedResource", 3);
        std::cout << "Reference count: " << shared1.use_count() << std::endl;
        
        {
            std::shared_ptr<Resource> shared2 = shared1;  // Share ownership
            std::cout << "Reference count: " << shared1.use_count() << std::endl;
            
            shared2->doWork();
            
            std::cout << "shared2 going out of scope...\n";
        }
        
        std::cout << "Reference count after shared2 destroyed: " << shared1.use_count() << std::endl;
        shared1->doWork();
        
        std::cout << "shared1 going out of scope...\n";
    }
    
    std::cout << "Resource destroyed when last shared_ptr is destroyed\n";
}

void smart_pointer_collection() {
    std::cout << "\n=== Smart Pointers in Collections ===\n";
    
    std::vector<std::unique_ptr<Resource>> resources;
    
    // Add resources to collection
    resources.push_back(std::make_unique<Resource>("Resource1", 4));
    resources.push_back(std::make_unique<Resource>("Resource2", 5));
    resources.push_back(std::make_unique<Resource>("Resource3", 6));
    
    std::cout << "Created " << resources.size() << " resources\n";
    
    for (const auto& resource : resources) {
        resource->doWork();
    }
    
    std::cout << "Vector going out of scope...\n";
    // All unique_ptrs and their resources automatically cleaned up
}

int main() {
    std::cout << "Smart Pointers Demo: Modern C++ Memory Management\n";
    std::cout << "═══════════════════════════════════════════════════════\n";
    
    dangerous_raw_pointers();
    unique_ptr_demo();
    shared_ptr_demo();
    smart_pointer_collection();
    
    std::cout << "\nKey Takeaways:\n";
    std::cout << "   • Use std::unique_ptr for single ownership\n";
    std::cout << "   • Use std::shared_ptr for shared ownership\n";
    std::cout << "   • Never use 'new' and 'delete' manually\n";
    std::cout << "   • Smart pointers prevent memory leaks automatically\n";
    
    return 0;
}
