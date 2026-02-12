#pragma once
#include "../mSTL/DoublyList.h"
#include "../mSTL/HashMap.h"
#include "../mSTL/AVLmap.h"
#include "car.h"
#include "reservation.h"

class CarSchedule;

class CarService final{

public:

	// instance getter
	static CarService& getInstance();
	

	// getter

	Car* findById(const std::string& carID) const;
	CarSchedule* getSchedule(const std::string& carID);

	mVector<Car*> getAllCars() const;
	const mVector<Car*>& findByTitle(const std::string& title) const;
	const mVector<Car*>& findByBrand(const std::string& Brand) const;
	const mVector<Car*>& findByType(const std::string& type) const;

	mVector<Car*> findByPrice(double minp, double maxp);
	// upd 
	void loadCars(mVector<pair<Car* , CarSchedule* >>& cars);

	void addCar(Car* car , CarSchedule* schedule , bool _isnew);

	void removeCar(const std::string& carid);

	void saveRequest(); // write after creat file manager class;

	void clearALL();
private:

	CarService();
	~CarService();
	
	DoublyList<Car*> _cars;
	
	HashMap<std::string , Car*> _carIdIndex;

	HashMap<std::string, CarSchedule* > _carId_schedule;
	
	AVLmap<std::string, mVector<Car*>> _titleIndex;

	HashMap<std::string, mVector<Car*>> _brandIndex;

	HashMap<std::string, mVector<Car*>> _typeIndex;

	AVLmap<double, mVector<Car*>> _priceIndex;

};