#pragma once




template<typename T1, typename T2>
struct pair
{
	T1 first;
	T2 second;
	
	pair(const T1& ele1, const T2& ele2) : first(ele1) , second(ele2){}

};