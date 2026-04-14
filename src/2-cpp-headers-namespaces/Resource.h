#pragma once
#include <string>
#include <iostream>

class Resource {
private:
    std::string name;
    int id;
    
public:
    Resource(const std::string& n, int i);
    ~Resource();
    void doWork();
    const std::string& getName() const;
};