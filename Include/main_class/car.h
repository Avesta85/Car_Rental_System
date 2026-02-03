#pragma once
#include <string>

struct Car {

	std::string _id;
	std::string _title;
	std::string _brand;
	std::string _type;
	double _price_per_day;

	Car();
	Car(const std::string& id,
		const std::string& title,
		const std::string& brand,
		const std::string& type,
		double price_per_day);

	static Car from_str(std::string& Car_form);
	std::string to_str();
};


