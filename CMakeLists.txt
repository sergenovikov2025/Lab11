# Serge Novikov 10/27/2025 Lab 11

cmake_minimum_required(VERSION 3.15)
project(Lab11 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Path to vcpkg
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/Users/hetze/Downloads/vcpkg-master/vcpkg-master/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

# Catch2
find_package(Catch2 CONFIG REQUIRED)

# Add cpp file
add_executable(lab11
    AVLTree.cpp
)

# Link Catch2 to main
target_link_libraries(lab11 PRIVATE Catch2::Catch2WithMain)