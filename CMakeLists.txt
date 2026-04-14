cmake_minimum_required(VERSION 3.15)
project(CPlusPlusReview VERSION 1.0.0 LANGUAGES CXX)

# Use C++20 for modern features
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Modern CMake: Keep binaries out of the source tree
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Add subdirectories (this is how you scale)
# add_subdirectory(external) 
add_subdirectory(src)
# add_subdirectory(tests)