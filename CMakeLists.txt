# CMakeList.txt : CMake project for CarRental, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)

project ("CarRental")

# Add source to this project's executable.
add_executable (CarRental
        CarRental.cpp
        Include/mSTL/HashMap.h
        Include/mSTL/pair.h
        Include/mSTL/AVLmap.h
        Include/mSTL/mVector.h
        Include/mSTL/heap.h
        Include/mSTL/DoublyList.h)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET CarRental PROPERTY CXX_STANDARD 20)
endif()

target_include_directories(CarRental PUBLIC ./Include)
# TODO: Add tests and install targets if needed.
