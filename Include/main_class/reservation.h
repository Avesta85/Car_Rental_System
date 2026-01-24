#pragma once
#include <string>
#include "main_class/Date.h"

class Car;
class Customer;



class Reservation {
public:
	//create and delete
	Reservation();
	Reservation(const std::string& id,
		Car* car,
		Customer* customer,
		const Date& start,
		const Date& end,
		const Date& request);


	// getter
	std::string& get_id()const;
	Car* get_car() const;
	Customer* get_customer() const;

	Date get_startDate() const;
	Date get_endDate() const;
	Date get_requestDate() const;


	// upd 
	

	// operator


private:
	std::string _id;
	Car* _car;
	Customer* _customer;

	Date _startDate;
	Date _endDate;
	Date _requestDate;

	bool active;

};