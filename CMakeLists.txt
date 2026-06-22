cmake_minimum_required(VERSION 3.10)
project(MemoryAllocator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define the source files
set(SOURCES
    main.cpp
    MemoryManager.cpp
    MemoryManager.h
)

# Create an executable
add_executable(MemoryAllocator ${SOURCES})
