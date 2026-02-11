#include "main_class/Date.h"
#include "main_class/mTime.h"
#include <iomanip>
#include <sstream>


Date::Date(size_t year, size_t month, size_t day , size_t hour , size_t minute , size_t second ) : time(
    hour, minute, second) {
    setYear(year);
    setMonth(month);
    setDay(day);
}

size_t Date::year() {
    return _Y;
}

size_t Date::month() {
    return _M;
}

size_t Date::day() {
    return _D;
}

size_t Date::dayDist() {
    return _D + _M*30 + _Y*365;
}

std::string Date::printed(bool _TimeDetail, bool _24format) const {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << _Y << " / "
            << std::setw(2) << std::setfill('0') << _M << " / "
            << std::setw(2) << std::setfill('0') << _D;
    if (_TimeDetail) {
        oss << " (" << time.printed(_24format) << ")";
    }
    return oss.str();
}

std::string Date::toDbString() const {
    std::ostringstream oss;
    oss << _Y << " " << _M << " " << _D << " "
        << time.hour() << " " << time.minute() << " " << time.second();
    return oss.str();
}

void Date::setYear(size_t yy) {
    if (yy >= 0) {
        _Y = yy;
    } else {
        throw std::out_of_range("Year must be non-negative");
    }
}

void Date::setMonth(size_t mm) {
    if (mm >= 0 && mm <= 12) {
        _M = mm;
    } else {
        throw std::out_of_range("Month must be between 1 and 12");
    }
}

void Date::setDay(size_t dd) {
    if (dd >= 0 && dd <= 31) {
        _D = dd;
    } else {
        throw std::out_of_range("Day must be between 1 and 31");
    }
}

void Date::clear() {
    _Y = 0;
    _M = 0;
    _D = 0;
    time.setHour(0);
    time.setMinute(0);
    time.setSecond(0);
}

bool Date::operator ==(const Date &other) const {
    return (_Y == other._Y && _M == other._M && _D == other._D && other.time == this->time);
}

bool Date::operator !=(const Date &other) const {
    return !(*this == other);
}

bool Date::operator >(const Date &other) const {
    if (_Y > other._Y) return true;
    if (_Y < other._Y) return false;
    if (_M > other._M) return true;
    if (_M < other._M) return false;
    if (_D > other._D) return true;
    if (_D < other._D) return false;
    return this->time > other.time;
}

bool Date::operator <(const Date &other) const {
    return !(*this > other);
}

bool Date::operator <=(const Date &other) const {
    return (*this < other || *this == other);
}

bool Date::operator >=(const Date &other) const {
    return (*this > other || *this == other);
}


Date Date::operator +(const Date &other) {
    size_t newYear = (const unsigned long long)_Y + other._Y;
    size_t newMonth = (const unsigned long long)_M + other._M;
    size_t newDay = (const unsigned long long)_D + other._D;

    if (newDay > 31) {
        newDay -= 31;
        newMonth++;
    }
    if (newMonth > 12) {
        newMonth -= 12;
        newYear++;
    }

    return Date(newYear, newMonth, newDay);
}

Date Date::operator -(const Date &other) {
    // For this project we only use the *magnitude* of the difference in days
    // (see Reservation::calculate_credit which calls .dayDist()).
    // To avoid unsigned underflow and weird Y/M borrow bugs, compute directly
    // on the scalar dayDist() values and encode the result entirely in _D.
    long long thisDays  = static_cast<long long>(dayDist());
    long long otherDays = static_cast<long long>(other._D + other._M * 30 + other._Y * 365);
    if (thisDays < otherDays) {
        throw std::invalid_argument("First date must be greater than or equal to second date");
    }
    long long diff = thisDays - otherDays;
    // Store the difference purely in the day field; Y and M are zero.
    return Date(0, 0, static_cast<size_t>(diff));
}

Date &Date::operator +=(const Date &other) {
    *this = *this + other;
    return *this;
}

Date &Date::operator -=(const Date &other) {
    *this = *this - other;
    return *this;
}
