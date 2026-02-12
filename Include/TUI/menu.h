#pragma once

#include "TUI.h"
#include "../mSTL/mVector.h"
#include "../main_class/car.h"
#include "../main_class/Date.h"
#include <string>
#include <vector>
#include <stdexcept>

struct GoToMainMenu : std::exception { const char* what() const noexcept override { return "GoToMainMenu"; } };

class User;
class CarSchedule;
class Customer;
class Staff;
class Maintenance;
class Manager;

class Menu {
public:
    static void run();

private:
    static void showHeader(const std::string& name, const std::string& role);

    static void runWelcome();
    static void runGuest();
    static void runLogin();
    static void runSignUp();
    static void runExit();

    static void runGuestShowCars();
    static mVector<Car*> getCarListWithFilter();
    static mVector<Car*> getCarListWithFilter(const std::string& roleForHeader);
    static void showCarListAndDetail(const mVector<Car*>& cars);

    static void runCustomer(Customer* customer);
    static void runCustomerShowCars(Customer*);
    static void runCustomerReservation(Customer* customer);
    static void runCustomerReservationList(Customer* customer);

    static void runStaff(Staff* staff);
    static void runStaffShowCarsAndActions(Staff* staff);
    static void runStaffUserList(Staff* staff);
    static void runStaffAddCar(Staff* staff);

    static void runMaintenance(Maintenance* maintenance);
    static void runManager(Manager* manager);

    static Date readDate(const std::string& prefix);
};
