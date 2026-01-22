#pragma once
#include <string>
class mTime {
public:
	// c & d
	mTime(size_t H=0, size_t M=0, size_t S=0);
	mTime();

	// getter
	size_t hour() const;
	size_t minute() const;
	size_t second() const;
	std::string printed(bool _24Format) const;
	
	//set
	void setHour(size_t H);
	void setMinute(size_t M);
	void setSecond(size_t S);

	void clear();
	
	// operator
	bool operator ==(const mTime& other) const;

	bool operator !=(const mTime& other) const;
	
	bool operator >(const mTime& other) const;
	bool operator <(const mTime& other) const;
	
	bool operator <=(const mTime& other) const;
	bool operator >=(const mTime& other) const;


private:

	size_t _H;
	size_t _M;
	size_t _S;
};