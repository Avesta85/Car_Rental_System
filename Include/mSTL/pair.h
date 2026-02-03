#pragma once




template<class T1, class T2>
struct pair
{
	T1 first;
	T2 second;
	
	pair()
		:first(T1()), second(T2())
	{
		;
	}
	pair(const T1& ele1, const T2& ele2) : first(ele1), second(ele2) {}

};