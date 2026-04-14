#include "Resource.h"

Resource::Resource(const std::string& n, int i) : name(n), id(i) {
    std::cout << "Created " << name << " (ID: " << id << ")" << std::endl;
}

Resource::~Resource() {
    std::cout << "Destroyed " << name << " (ID: " << id << ")" << std::endl;
}

void Resource::doWork(){
    std::cout << name << " is working..." << std::endl;
}

const std::string& Resource::getName() const { return name; }