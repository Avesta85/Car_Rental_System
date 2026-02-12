#include "main_class/Customer.h"
#include "main_class/CarSchedule.h"
#include "main_class/Carservice.h"
#include "file/FileManager.h"

Customer::Customer()
    : User(), debit(0) {
}

Customer::Customer(const std::string& username, const std::string& hashedpass, mVector<Reservation*>& reservations)
    : User(username, hashedpass), _reservations(reservations), debit(0) {
}

std::string Customer::get_role() const {
    return "Customer";
}

bool Customer::addReservation(Reservation* r) {
    if (r == nullptr) {
        return false;
    }
    CarSchedule* sched = CarService::getInstance().getSchedule(r->get_car());
    if (!sched) return false;
    if (sched->addReservation(r)) {
        _reservations.push_back(r);
        return true;
    }

    return false;
}

bool Customer::cancelReservation(const std::string& resID) {
    if (resID.empty()) {
        return false;
    }
    for (auto & p : _reservations) {
        if (p != nullptr && p->get_id() == resID) {
            CarSchedule* sched = CarService::getInstance().getSchedule(p->get_car());
            if (sched) sched->cancelReservation(p);
            auto it = _reservations.find(p);
            if (it != _reservations.end())
                _reservations.remove(it);
            FileManager::getInstance().removeReservationFromPool(p);
            return true;
        }
    }
    return false;
}

pair<bool, double> Customer::extension_check(Reservation *r, Date new_end) {
    pair<bool, double> result(false, 0.0);
    if (r == nullptr) {
        return result;
    }

    if (!(new_end > r->get_endDate())) {
        return result;
    }
    auto *schedule = CarService::getInstance().getSchedule(r->get_car());
    if (!schedule) {
        return result;
    }
    if (schedule->hasConflict(r->get_endDate(), new_end)) {
        return result;
    }

    Date delta = new_end - r->get_endDate();
    size_t extraDays = delta.dayDist();
    if (extraDays == 0) {
        return result;
    }

    Car *car = CarService::getInstance().findById(r->get_car());
    if (!car) {
        return result;
    }

    double extraCost = static_cast<double>(extraDays) * car->_price_per_day;
    result.first = true;
    result.second = extraCost;
    return result;
}

void Customer::extension_apply(Reservation *r, Date new_end) {
    if (r == nullptr) return;
    r->get_endDate() = new_end;
}

const mVector<Reservation *> Customer::get_active_reservations() const {
    mVector<Reservation*> res;
    for (auto& p : _reservations) {
        if (p != nullptr and p->get_status() == Reservation_Status::Active) {
            res.push_back(p);
        }
    }
    return res;
}

const DoublyList<Reservation*>& Customer::getReservations() const {
    return _reservations;
}

void Customer::update_total_debit(Date today) {
    double total_debit = 0;
    for (auto& p : _reservations) {
        if (p != nullptr && !p->get_paied()) {
            double cred = 0.0;
            try { cred = p->calculate_credit(today); } catch (...) {}
            total_debit += cred;
        }
    }
    debit = total_debit;
}

void Customer::pay_debit(Reservation *r) {
    if (r == nullptr) return;
    r->paied();
    paied_log.push_back("Reservation " + r->get_id() + " paid");
}

void Customer::set_paied_log(const mVector<std::string>& logs) {
    paied_log = logs;
}

const mVector<std::string>& Customer::get_paied_log() const {
    return paied_log;
}

double Customer::get_debit() const {
    return debit;
}

void Customer::set_debit(double d) {
    debit = d;
}


