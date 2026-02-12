#pragma once
// ok
#include "../mSTL/mVector.h"
#include "../mSTL/pair.h"
#include "../main_class/car.h"
#include "../main_class/CarSchedule.h"
#include "../main_class/reservation.h"
#include "../main_class/Date.h"
#include "../main_class/user.h"
#include <sqlite3.h>

class FileManager final {

public:
    static FileManager& getInstance();

    void LoadFile();
    void SaveFile();

    void ClearMemory();

    pair<Car*, CarSchedule*> createCar();
    void removeCar(const std::string& carid);

    Reservation* Create_Reservation(const std::string& customer_id, const std::string& car_id,
                                   const Date& start, const Date& end, const Date& request);
    void AddReservationToPool(Reservation* r);
    void removeReservationFromPool(Reservation* r);

    bool uniqeUname(std::string name);
    User* getUser(const std::string& username);
    const mVector<User*>& getUsers() const;
    User* signIn(std::string username, std::string password);
    User* signUp_customer(std::string username, std::string password);
    User* Add_staff(std::string username, std::string password);
    User* Add_maintence(std::string username, std::string password);
    User* Add_manager(std::string username, std::string password);

private:
    FileManager();
    static const std::string filepath;
    static sqlite3* db;
    mVector<Reservation*> Reservation_pool;
    mVector<User*> User_pool;
    mVector<Car*> Car_pool;
    mVector<CarSchedule*> CarSchedule_pool;
    AVLmap<std::string , User*> User_index;
};


