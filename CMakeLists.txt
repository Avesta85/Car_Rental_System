# CMakeList.txt : CMake project for CarRental, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)
project ("CarRental")



if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()
# Add source to this project's executable.
add_executable (CarRental "CarRental.cpp" "CarRental.h"  "Include/mSTL/mVector.h"  "Include/mSTL/heap.h" "Include/mSTL/mfunction.h" "Include/mSTL/HashMap.h"  "Include/mSTL/DoublyList.h" "Include/mSTL/AVLmap.h" "Include/mSTL/pair.h" "Include/main_class/mTime.h" "src/main_class/mTime.cpp" "Include/main_class/Date.h" "src/main_class/Date.cpp" "Include/main_class/car.h" "Include/main_class/user.h" "Include/main_class/reservation.h" "src/main_class/car.cpp" "src/main_class/user.cpp" "Include/main_class/Carservice.h" "Include/main_class/CarSchedule.h" "src/main_class/CarSchedule.cpp" "Include/main_class/Rental.h")
target_include_directories(CarRental PUBLIC Include)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET CarRental PROPERTY CXX_STANDARD 20)
endif()


# TODO: Add tests and install targets if needed.
