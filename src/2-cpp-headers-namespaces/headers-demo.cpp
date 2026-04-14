#include <iostream>
#include "Resource.h"  // Our custom header

int main() {
    Resource r("HeaderDemo", 100);
    r.doWork();
    return 0;
}