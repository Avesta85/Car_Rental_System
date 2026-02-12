#include "../../Include/main_class/CarSchedule.h"
#include <future>
#include <sstream>

CarSchedule::CarSchedule(mVector<Reservation *>& reservationList,
                         mVector<Reservation*>& waitList,
                         scheduleStatus status)
	: _waitList(waitList),
	  _status(status)
{
	for (Reservation* r : reservationList) {
		_reservations.add(r->get_startDate(), r);
	}
}

bool CarSchedule::hasConflict(const Date &start, const Date &end) const {
	auto f_find= std::async(std::launch::async,[&]() {
		return this->_reservations.find(start);
	});
	auto f_low = std::async(std::launch::async,[&]() {
		return this->_reservations.lower_bound(start);
	});
	auto f_up = std::async(std::launch::async,[&]() {
		return this->_reservations.upper_bound(start);
	});

	auto f_fptr = f_find.get();
	if (f_fptr != _reservations.end())
		return true;
	auto f_lptr = f_low.get();
	if (f_lptr != _reservations.end() && f_lptr->_value->get_endDate() > start)
		return true;
	auto f_uptr = f_up.get();
	if (f_uptr != _reservations.end() && f_uptr->_value->get_startDate() < end)
		return true;

	return false;
}

Reservation* CarSchedule::current_Rental_detail(){
	if (_waitList.empty()) {
		return nullptr;
	}
	return _waitList.top();
}

scheduleStatus CarSchedule::status() const {
	return _status;
}

bool CarSchedule::addReservation(Reservation *r)
{
	if (hasConflict(r->get_startDate() , r->get_endDate()))
		return false;

	_reservations.add(r->get_startDate(), r);
	_waitList.push(r);
	_status = scheduleStatus::Rented;
	if (!_waitList.empty())
		_waitList.top()->Active();
	return true;
}

bool CarSchedule::cancelReservation(Reservation *r) {
	auto it = _reservations.find(r->get_startDate());
	if (it != _reservations.end() && it->_value == r) {
		_reservations.pop(it);
		mVector<Reservation*> remaining = _reservations.allValues();
		_waitList.clear();
		for (size_t i = 0; i < remaining.size(); ++i)
			_waitList.push(remaining[i]);

		if (_waitList.empty()) {
			_status = scheduleStatus::Available;
		}
		return true;
	}
	return false;
}

void CarSchedule::set_status(scheduleStatus status) {
	_status = status;
}

void CarSchedule::next_Reservation() {
	if (_waitList.size() == 0)
		return;
	_waitList.top()->Finished();
	_waitList.pop();

	while (!_waitList.empty()) {
		Reservation* it = _waitList.top();
		auto f_it = _reservations.find(it->get_startDate());
		if (f_it == _reservations.end()) {
			_waitList.pop();
		} else {
			it->Active();
			break;
		}
	}
	if (_waitList.empty())
		_status = scheduleStatus::Available;
}

void CarSchedule::repair() {
	if (_status != scheduleStatus::Maintenance)
		throw std::logic_error(" rapair Available car");

	if (_reservations.empty()) {
		_status = scheduleStatus::Available;
		return;
	}
	else {
		_status = scheduleStatus::Rented;
	}
}

std::string CarSchedule::PrintDetailes() {
	size_t count = _reservations.size();
	Reservation *active = nullptr;
	if (!_waitList.empty()) {
		active = _waitList.top();
	}


	Date lastFree;
	if (!_reservations.empty()) {
		mVector<Reservation *> all = _reservations.Range_query(Date(0,0,0), Date(9999,12,31));
		if (all.size() > 0) {
			lastFree = all[0]->get_endDate();
			for (size_t i = 1; i < all.size(); ++i) {
				if (all[i]->get_endDate() > lastFree) {
					lastFree = all[i]->get_endDate();
				}
			}
		}
	}

	std::ostringstream oss;
	oss << "Reservations: " << count;
	if (active) {
		oss << " | Active reservation ID=" << active->get_id()
		    << " from " << active->get_startDate().printed(false, true)
		    << " to " << active->get_endDate().printed(false, true);
	} else {
		oss << " | No active reservation";
	}

	if (!_reservations.empty()) {
		oss << " | Free after: " << lastFree.printed(false, true);
	} else {
		oss << " | Currently free";
	}

	return oss.str();
}
