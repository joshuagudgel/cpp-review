# Define the executable target
add_executable(hello-world hello-world.cpp)

# If you create a library later, you'd link it like this:
# target_link_libraries(hello-world PRIVATE MyCoreLibrary)

# Add include directories specifically to this target
target_include_directories(hello-world PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})