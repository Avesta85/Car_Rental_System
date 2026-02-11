#include "main_class/Maintenance.h"

#include "main_class/Carservice.h"

Maintenance::Maintenance()
    : User() {
}

Maintenance::Maintenance(const std::string& username, const std::string& hashedpass)
    : User(username, hashedpass) {
}

std::string Maintenance::get_role() const {
    return "Maintenance";
}

void Maintenance::addRepairRecord(std::string &log, Date finished, double total_price, Car * car) {
    all_maintenance_logs.push_back(maintenance_log(log, finished, total_price, car));
    CarService::getInstance().getSchedule(car->_id)->repair();
}

void Maintenance::Mark4Repair(Car * car) {
    CarService::getInstance().getSchedule(car->_id)->set_status(scheduleStatus::Maintenance);
}

mVector<std::string> Maintenance::retrieveRepairRecords() {
    mVector<std::string> res;
    for (size_t i = 0; i < all_maintenance_logs.size(); ++i)
        res.push_back(all_maintenance_logs[i].log);
    return res;
}

