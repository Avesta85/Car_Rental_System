#include "../../Include/main_class/car.h"

Car::Car()
{
	this->_id = "";
}

Car::Car(const std::string& id, const std::string& title,
	const std::string& brand, const std::string& type, double price_per_day)
	:_id(id), _title(title) , _brand(brand), _type(type) , _price_per_day(price_per_day)
{
	;
}

std::string Car::to_string() const {
	std::string result = "[";
	result += _id;
	result += "] ";
	result += _brand;
	if (!_brand.empty() && !_title.empty()) result += " ";
	result += _title;
	if (!_type.empty()) {
		result += " (";
		result += _type;
		result += ")";
	}
	result += " - ";
	result += std::to_string(_price_per_day);
	result += "/day";
	return result;
}
