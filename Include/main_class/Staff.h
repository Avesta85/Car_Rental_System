#pragma once
#include "main_class/car.h"
#include "main_class/CarSchedule.h"
#include "user.h"


class Staff final : public User {
public:
    Staff();
    Staff(const std::string& username, const std::string& hashedpass);

    std::string get_role() const override;

    void Active_Next_Reservation(Car* car);
    void change_car_status(Car* car , scheduleStatus status);
    void add_car(Car* car , CarSchedule* schedule);
    void remove_car(std::string carID);
private:
};