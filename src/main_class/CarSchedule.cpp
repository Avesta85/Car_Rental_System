#include "main_class/CarSchedule.h"

CarSchedule::CarSchedule()
{
}

CarSchedule::CarSchedule(mVector<Reservation*>& reservationList, mVector<Reservation*>& waitList,
						 const Rental& current_details, scheduleStatus status)
	:_waitList(waitList) , _current_Rented(current_details) , _status(status)
{
	for (auto& Rptr : reservationList) {
		_reservations.add(Rptr->get_startDate(), Rptr);
	}
}

bool CarSchedule::addReservation(Reservation* r)
{
	if (this->hasConflict(r->get_startDate(), r->get_endDate()))
		return false;
	_reservations.add(r->get_startDate(), r);
	return true;
}

void CarSchedule::cancelReservation(Reservation* r)
{
	auto cur = _reservations.search( key = r->get_startDate());
}
