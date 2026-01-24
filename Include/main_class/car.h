#pragma once
#include <string>

enum class CarStatus {
	Available,
	Reserved,
	Rented,
	Maintenance
};

struct Car {

	std::string _id;
	std::string _title;
	std::string _brand;
	std::string _type;
	double _price_per_day;
	CarStatus _status;

	Car();
	Car(const std::string& id,
		const std::string& title,
		const std::string& brand,
		const std::string& type,
		double price_per_day,
		CarStatus status = CarStatus::Available);

	static Car from_str(std::string& Car_form);
	std::string to_str();
};


