#pragma once
#include <string>
#include "car.h"
#include "Date.h"
#include "user.h"
#include "../mSTL/mVector.h"

struct maintenance_log {
    std::string log;
    Date finished;
    double total_price;
    Car* car;
    maintenance_log() : car(nullptr) ,finished(Date()){};
    maintenance_log(std::string& log , Date finished , double total_price , Car* car)
        : log(log) , finished(finished) , total_price(total_price) , car(car)
    {
        ;
    }

};
class Maintenance final : public User {
public:
    Maintenance();
    Maintenance(const std::string& username, const std::string& hashedpass);

    std::string get_role() const override;


    void addRepairRecord(std::string& log , Date finished , double total_price , Car*);
    void Mark4Repair(Car* car);

    mVector<std::string> retrieveRepairRecords();

private:
    mVector<maintenance_log> all_maintenance_logs;
};
