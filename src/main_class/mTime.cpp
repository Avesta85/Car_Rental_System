#include "main_class/mTime.h"
#include <iomanip>
#include <sstream>


mTime::mTime(size_t H, size_t M, size_t S) {
    setHour(H);
    setMinute(M);
    setSecond(S);
}
mTime::mTime() {
    setHour(0);
    setMinute(0);
    setSecond(0);
}


size_t mTime::hour() const {
    return _H;
}

size_t mTime::minute() const {
    return _M;
}

size_t mTime::second() const {
    return _S;
}

std::string mTime::printed(bool _24Format) const {
    std::ostringstream oss;
    if (_24Format) {
        oss << std::setw(2) << std::setfill('0') << _H << " : "
            << std::setw(2) << std::setfill('0') << _M << " : "
            << std::setw(2) << std::setfill('0') << _S;
    }
    else {
        size_t hour12 = (_H % 12 == 0) ? 12 : _H % 12;
        oss << std::setw(2) << std::setfill('0') << hour12 << " : "
            << std::setw(2) << std::setfill('0') << _M << " : "
            << std::setw(2) << std::setfill('0') << _S
            << ((_H < 12) ? " AM" : " PM");
    }
    return oss.str();
}


void mTime::setHour(size_t H) {
    if (H >= 0 and H <= 24) {
        _H = H;
    }
    else {
        throw std::out_of_range("Hour must be between 0 and 24");
    }
}

void mTime::setMinute(size_t M) {
    if (M >= 0 and M < 60) {
        _M = M;
    }
    else {
        throw std::out_of_range("Minute must be between 0 and 59");
    }
}

void mTime::setSecond(size_t S) {
    if (S >= 0 and S < 60) {
        _S = S;
    }
    else {
        throw std::out_of_range("Second must be between 0 and 59");
    }
}

void mTime::clear() {
    _H = 0;
    _M = 0;
    _S = 0;
}
bool mTime::operator ==(const mTime& other) const {
    return (_H == other._H and _M == other._M and _S == other._S);
}

bool mTime::operator !=(const mTime& other) const {
    return !(*this == other);
}

bool mTime::operator >(const mTime& other) const {
    if (_H > other._H) return true;
    if (_H < other._H) return false;
    if (_M > other._M) return true;
    if (_M < other._M) return false;
    return _S > other._S;
}

bool mTime::operator <(const mTime& other) const {
    return !(*this > other);
}

bool mTime::operator <=(const mTime& other) const {
    return (*this < other or *this == other);
}

bool mTime::operator >=(const mTime& other) const {
    return (*this > other or *this == other);
}