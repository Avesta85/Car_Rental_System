#include "main_class/Staff.h"
#include "main_class/Carservice.h"
#include "file/FileManager.h"

Staff::Staff()
    : User() {
}

Staff::Staff(const std::string& username, const std::string& hashedpass)
    : User(username, hashedpass) {
}

std::string Staff::get_role() const {
    return "Staff";
}

void Staff::Active_Next_Reservation(Car * car) {
    CarService::getInstance().getSchedule(car->_id)->next_Reservation();
}

void Staff::change_car_status(Car *car, scheduleStatus status) {
    CarService::getInstance().getSchedule(car->_id)->set_status(status);
}

void Staff::add_car(Car *car, CarSchedule *schedule) {
    CarService::getInstance().addCar(car, schedule, false);
}

void Staff::remove_car(std::string carID) {
    FileManager::getInstance().removeCar(carID);
}

