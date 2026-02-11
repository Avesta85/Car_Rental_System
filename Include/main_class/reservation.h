#pragma once
#include <string>
#include "Date.h"

class Car;
class Customer;

enum class Reservation_Status {
    InQueue,
    Active,
    Finished
};
class Reservation {
public:
    //create and delete
    Reservation();

    Reservation(const std::string &id,
                const std::string& carID,
                const std::string& customerID,
                const Date &start,
                const Date &end,
                const Date &request,
                const Reservation_Status status,
                bool paied);


    // getter
    std::string get_id() const;

    std::string get_car() const;

    std::string get_customer() const;

    const Date &get_startDate() const;

    const Date &get_endDate() const;

    const Date &get_requestDate() const;

    Date &get_startDate();

    Date &get_endDate();

    Date &get_requestDate();

    Reservation_Status get_status() const;

    bool get_paied() const;

    double calculate_credit(Date today);
    void paied();


    // upd
    void inQueue();

    void Active();

    void Finished();

    // operator


private:
    std::string _id;
    std::string _carID;
    std::string _customerID;

    Date _startDate;
    Date _endDate;
    Date _requestDate;

    Reservation_Status _status;
    bool _paied;
};
