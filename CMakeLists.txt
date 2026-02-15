cmake_minimum_required(VERSION 3.1)
project(ThreadPoolProducerConsumer)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create the executable
add_executable(thread_pool_app main.cpp)

# Link pthread library (required for std::thread on macOS/Linux)
find_package(Threads REQUIRED)
target_link_libraries(thread_pool_app PRIVATE Threads::Threads)

# Set compiler flags for better diagnostics
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(thread_pool_app PRIVATE -Wall -Wextra -Wpedantic)
endif()
