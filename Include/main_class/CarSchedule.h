#pragma once
// ok

#include "reservation.h"
#include "../mSTL/mVector.h"
#include "../mSTL/AVLmap.h"
#include "../mSTL/heap.h"

enum class scheduleStatus {
	Rented,
	Available,
	Maintenance
};

class CarSchedule{
public:
	// create and delete
	CarSchedule( mVector<Reservation *>& reservationList, mVector<Reservation*>& waitList
				,scheduleStatus status);




	// access
	bool hasConflict(const Date& start, const Date& end) const;
    Reservation* current_Rental_detail();
    scheduleStatus status() const;
    std::string PrintDetailes();
	// upd
	bool addReservation(Reservation* r);
	bool cancelReservation(Reservation* r);
	void set_status(scheduleStatus status);
	void next_Reservation();
	void repair();

	private:

	struct WaitListCompare {
		bool operator()(Reservation* elem1, Reservation* elem2) const {
			return elem1->get_requestDate() < elem2->get_requestDate();
		}
	};

	using WaitListHeap = Heap<Reservation*, WaitListCompare>;

	AVLmap<Date, Reservation*> _reservations;

	WaitListHeap _waitList; // -> top == current reservation

	scheduleStatus _status;

};
