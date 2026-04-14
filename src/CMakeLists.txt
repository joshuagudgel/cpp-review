# Define the executable target
add_executable(hello-world hello-world.cpp)

# Memory Safety Demo Executables
add_executable(raii-demo 1-cpp-mem-safety/raii-demo.cpp)
add_executable(smart-pointers 1-cpp-mem-safety/smart-pointers.cpp)
add_executable(containers-demo 1-cpp-mem-safety/containers-demo.cpp)
add_executable(references-demo 1-cpp-mem-safety/references-demo.cpp)
# Headers, Namespaces and Build Systems Demo Executables
add_executable(headers-demo 
    2-cpp-headers-namespaces/headers-demo.cpp 
    2-cpp-headers-namespaces/Resource.cpp)
add_executable(namespaces-demo
    2-cpp-headers-namespaces/namespaces-demo.cpp 
    2-cpp-headers-namespaces/math-utils.cpp)

# Create a reusable library from our utility classes
add_library(learning_utils STATIC 
    2-cpp-headers-namespaces/Resource.cpp
    2-cpp-headers-namespaces/math-utils.cpp)

# Add include directories specifically to this target
target_include_directories(headers-demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(namespaces-demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})