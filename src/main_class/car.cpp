#include "main_class/car.h"

Car::Car()
{
	this->_id = -1;
}

Car::Car(const std::string& id, const std::string& title,
	const std::string& brand, const std::string& type, double price_per_day, CarStatus status)
	:_id(id), _title(title) , _brand(brand), _type(type) , _price_per_day(price_per_day) , _status(status)
{
	;
}
