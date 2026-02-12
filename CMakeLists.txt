# CMakeList.txt : CMake project for CarRental, include source and define
# project specific logic here.
#
cmake_minimum_required(VERSION 3.21)


project("CarRental")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SQLite3 REQUIRED)

# Add source to this project's executable.
add_executable (CarRental
        CarRental.cpp
        src/TUI/menu.cpp
        src/file/FileManager.cpp
        src/main_class/user.cpp
        src/main_class/mTime.cpp
        src/main_class/Date.cpp
        src/main_class/car.cpp
        src/main_class/Customer.cpp
        src/main_class/Staff.cpp
        src/main_class/Manager.cpp
        src/main_class/Maintenance.cpp
        src/main_class/CarSchedule.cpp
        src/main_class/Reservation.cpp
        src/main_class/Carservice.cpp
)

target_link_libraries(CarRental PUBLIC SQLite::SQLite3)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET CarRental PROPERTY CXX_STANDARD 20)
endif()
target_include_directories(CarRental PUBLIC ${SQLite3_INCLUDE_DIRS})
target_include_directories(CarRental PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Include")
# TODO: Add tests and install targets if needed.
