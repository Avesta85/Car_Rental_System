#pragma once
#include "mVector.h"


template<typename T ,typename Compare>
class Heap {
public;
	// create and delete

	Heap();
	Heap(const Heap<T,Compare>& other);
	heap(const mVector<T>& base);
	
	~Heap();

	// getter
		
	T& top()const;
	
	bool empty()const;

	// upd
	void push();

	void pop();
	
	void clear();

	//operator

	Heap& operator =(const Heap<T, Compare>& other);

private:

	void downHeap(size_t index);
	void upHeap(size_t index);

	mVector<T> m_container;
};
