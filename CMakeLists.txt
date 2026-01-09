cmake_minimum_required(VERSION 3.10)
project(3leghorse-injector VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(injector src/main.cpp src/injector.cpp src/antidebug.cpp src/manual_mapper.cpp src/process_hollower.cpp)

# Include directories
target_include_directories(injector PRIVATE include)

# Link libraries (if needed)
target_link_libraries(injector PRIVATE)

# Compiler flags for release
if(MSVC)
    target_compile_options(injector PRIVATE /W4 /MT)
endif()