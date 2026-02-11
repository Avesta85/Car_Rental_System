#pragma once
#include "mVector.h"
#include "mfunction.h"

template<typename T ,typename Compare>
class Heap {
public:
	// create and delete

	Heap();

	Heap(const Heap<T,Compare>& other);
	
	Heap(mVector<T>& base);
	
	~Heap();

	// getter
		
	T& top();
	
	size_t size() const;

	bool empty()const;

	// upd
	void push(const T& elem);

	void pop();
	
	void clear();

	//operator

	Heap<T, Compare>& operator =(const Heap<T, Compare>& other);

private:

	void downHeap(size_t index);
	void upHeap(size_t index);

	mVector<T> m_container;
	Compare m_comp;
};

template<typename T, typename Compare>
inline Heap<T, Compare>::Heap()
	:m_container()
{
	m_container.push_back(T());
}

template<typename T, typename Compare>
inline Heap<T, Compare>::Heap(const Heap<T, Compare>& other)
	:m_container(other.m_container), m_comp(other.m_comp)
{
	if (m_container.size() == 0)
		m_container.push_back(T());
}

template<typename T, typename Compare>
inline Heap<T, Compare>::Heap(mVector<T>& base)
	: m_container()
{
	m_container.reserve(base.size() + 1);
	m_container.push_back(T());
	for (size_t i = 0; i < base.size(); i++)
		m_container.push_back(base[i]);
	for (size_t i = (m_container.size() - 1) / 2; i >= 1; i--)
		downHeap(i);
}

template<typename T, typename Compare>
inline Heap<T, Compare>::~Heap()
{
	;
}

template<typename T, typename Compare>
inline T& Heap<T, Compare>::top()
{
	if (m_container.size() < 2)
		throw std::out_of_range("Heap is empty");
	
	return m_container[1];
}

template<typename T, typename Compare>
inline size_t Heap<T, Compare>::size() const
{
	if (empty())
		return 0;

	return m_container.size() - 1;
}

template<typename T, typename Compare>
inline bool Heap<T, Compare>::empty() const
{
	return m_container.size() <2;
}

template<typename T, typename Compare>
inline void Heap<T, Compare>::push(const T& elem)
{
	m_container.push_back(elem);
	upHeap(m_container.size() - 1);
}

template<typename T, typename Compare>
inline void Heap<T, Compare>::pop()
{
	if (size() < 1)
		throw std::runtime_error("try to pop from empty heap");
	m_container[1] = m_container[m_container.size() - 1];
	m_container.pop_back();
	downHeap(1);
}

template<typename T, typename Compare>
inline void Heap<T, Compare>::clear()
{
	m_container.clear();
	m_container.push_back(T());
}

template<typename T, typename Compare>
inline Heap<T,Compare>& Heap<T, Compare>::operator=(const Heap<T, Compare>& other)
{
	if (this == &other)
		return *this;
	m_container = other.m_container;
	m_comp = other.m_comp;

	return *this;
}

template<typename T, typename Compare>
inline void Heap<T, Compare>::downHeap(size_t index)
{
	while (true) {
		size_t l = index << 1;
		size_t r = l | 1;
		size_t swpc = index;

		if (l < m_container.size() and m_comp(m_container[l], m_container[swpc]))
			swpc = l;

		if (r < m_container.size() and m_comp(m_container[r], m_container[swpc]))
			swpc = r;

		if (swpc != index) {
			std::swap(m_container[index], m_container[swpc]);
			index = swpc;
		}
		else
			break;
		
	}
}

template<typename T, typename Compare>
inline void Heap<T, Compare>::upHeap(size_t index)
{
	size_t  par = index  >> 1;
	while (par >= 1 and m_comp(m_container[index], m_container[par] ))
	{
		std::swap(m_container[index], m_container[par]);
		index = par;
		par = index >> 1;
	}
}
