#pragma once
#include <mSTL/AVLmap.h>
#include <mSTL/heap.h>
#include <main_class/reservation.h>
#include "main_class/Rental.h"


enum class scheduleStatus {
	Rented,
	Available,
	Maintenance
};

class CarSchedule{
public:

	CarSchedule();
	CarSchedule( mVector<Reservation *>& reservationList, mVector<Reservation*>& waitList
				,const Rental& current_details , scheduleStatus status);

	bool hasConflict(const Date& start, const Date& end) const;
	bool addReservation(Reservation* r);
	void cancelReservation(Reservation* r);

private:
	
	AVLmap<Date, Reservation*> _reservations;

	Heap < Reservation*, decltype([](Reservation* elem1, Reservation* elem2) {
		return elem1->get_requestDate() < elem2->get_requestDate();
		}) > _waitList;
	
	Rental _current_Rented;

	scheduleStatus _status;
};
