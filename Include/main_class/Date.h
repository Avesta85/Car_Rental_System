#pragma once
#include <string>
#include "main_class/mTime.h"

class Date
{
public:
	Date(size_t year = 0, size_t month = 0, size_t day = 0 , size_t hour =0 , size_t minute =0 , size_t second =0 );
	
	// getter
	size_t year();
	size_t month();
	size_t day();

	std::string printed(bool _TimeDetial , bool _24format) const;

	// setter

	void setYear(size_t yy);
	void setMonth(size_t mm);
	void setDay(size_t dd);
	void clear(); 

	// operator

	bool operator ==(const Date& other) const;

	bool operator !=(const Date& other) const;

	bool operator >(const Date& other) const;
	bool operator <(const Date& other) const;

	bool operator <=(const Date& other) const;
	bool operator >=(const Date& other) const ;
	
	Date operator +(const Date& other) ;
	Date operator -(const Date& other) ;

	Date& operator +=(const Date& other) ;
	Date& operator -=(const Date& other) ;


private:
	mTime time;
	size_t _Y;
	size_t _M;
	size_t _D;

};
