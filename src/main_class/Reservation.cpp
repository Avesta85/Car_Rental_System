#pragma  once
#include "main_class/reservation.h"
#include "main_class/car.h"
#include "file/FileManager.h"
#include "main_class/Carservice.h"

Reservation::Reservation()
{
    ;
}

Reservation::Reservation(const std::string &id, const std::string & carId, const std::string & customerID, const Date &start, const Date &end,
const Date &request, const Reservation_Status status , bool paid)
        : _id(id) , _carID(carId), _customerID(customerID), _startDate(start), _endDate(end), _requestDate(request) ,
            _status(status) , _paied(paid)
{
    ;
}

std::string Reservation::get_id() const {
    return _id;
}

std::string Reservation::get_car() const {
    return _carID;
}

std::string Reservation::get_customer() const {
    return _customerID;
}

const Date & Reservation::get_startDate() const {
    return _startDate;
}

const Date & Reservation::get_endDate() const {
    return _endDate;
}

const Date & Reservation::get_requestDate() const {
    return _requestDate;
}

Date & Reservation::get_startDate() {
    return _startDate;
}

Date & Reservation::get_endDate() {
    return _endDate;
}

Date & Reservation::get_requestDate() {
    return _requestDate;
}

Reservation_Status Reservation::get_status() const {
    return _status;
}

bool Reservation::get_paied() const {return _paied;}

double Reservation::calculate_credit(Date today)  {
    return (((today - _endDate).dayDist() * 1.5) + (_endDate - _startDate).dayDist()) * CarService::getInstance().findById(_carID)->_price_per_day;
}

void Reservation::paied() {_paied=true;}

void Reservation::inQueue() {_status = Reservation_Status::InQueue;}

void Reservation::Active() {  _status = Reservation_Status::Active;}

void Reservation::Finished() { _status = Reservation_Status::Finished;}
