#pragma once
#include "mSTL/DoublyList.h"
#include "mSTL/HashMap.h"
#include "mSTL/AVLmap.h"
#include "car.h"

class CarSchedule;



enum class update_status {
	deleted,
	updated,
	added
};

class CarService final{

public:

	// instance getter
	static CarService& getInstance();
	

	// getter

	Car* findById(const std::string& carID) const;
	CarSchedule* getSchedule(const std::string& carID) const;

	const mVector<Car*> findByTitle(const std::string& title) const;
	const mVector<Car*> findByBrand(const std::string& Brand) const;
	const mVector<Car*> findByType(const std::string& type) const;

	const mVector<Car*> findByPrice(double minp, double maxp) const;

	
	// upd 
	void loadCar(const DoublyList<Car*>& cars);

	void addCar(Car* car);

	void removeCar(const std::string& carid);

	void save();

private:

	CarService();
	~CarService();
	
	DoublyList<Car*> _cars;
	
	HashMap<std::string , Car*> _carIdIndex;
	
	AVLmap<std::string, mVector<Car*>> _titleIndex;

	HashMap<std::string, mVector<Car*>> _brandIndex;

	HashMap<std::string, mVector<Car*>> _typeIndex;

	AVLmap<double, mVector<Car*>> _priceIndex;
	
	DoublyList<pair<update_status, std::string>> updated_cars;
	
};