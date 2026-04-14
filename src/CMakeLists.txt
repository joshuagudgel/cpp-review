# Define the executable target
add_executable(hello-world hello-world.cpp)

# Memory Safety Demo Executables
add_executable(raii-demo 1-cpp-mem-safety/raii-demo.cpp)
add_executable(smart-pointers 1-cpp-mem-safety/smart-pointers.cpp)
add_executable(containers-demo 1-cpp-mem-safety/containers-demo.cpp)
add_executable(references-demo 1-cpp-mem-safety/references-demo.cpp)

# If you create a library later, you'd link it like this:
# target_link_libraries(hello-world PRIVATE MyCoreLibrary)

# Add include directories specifically to this target
target_include_directories(hello-world PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})