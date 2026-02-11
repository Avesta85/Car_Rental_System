#pragma once
#include <stdexcept>

#include "main_class/CarSchedule.h"
// -------------Doubly Node

template<typename T>
class DNode {

public:
	//create and delete

	DNode();
	DNode(const T& value, DNode<T>* next = nullptr, DNode<T>* prev = nullptr);
	DNode(const DNode& other);
	~DNode();

	//getter
	T& value();

	const T& value() const;

	DNode<T>* next() const;

	DNode<T>* prev() const;

	//setter

	void setValue(const T& val);

	void setNext(DNode<T>* next_ptr);

	void setPrev(DNode<T>* Prev_ptr);

	// operator

	DNode<T>& operator =(const DNode& other);

	//Static

	static DNode<T>* Create_Node(const T& val = T(), DNode<T>* next = nullptr, DNode<T>* prev = nullptr);

private:

	T m_Data;

	DNode<T>* m_nextPtr;
	DNode<T>* m_prevPtr;
};

template<typename T>
inline DNode<T>::DNode()
	: m_Data(), m_nextPtr(nullptr), m_prevPtr(nullptr)
{
}

template<typename T>
inline DNode<T>::DNode(const T& value, DNode<T>* next, DNode<T>* prev)
	: m_Data(value), m_nextPtr(next), m_prevPtr(prev)
{
}

template<typename T>
inline DNode<T>::DNode(const DNode& other)
	: m_Data(other.m_Data), m_nextPtr(other.m_nextPtr), m_prevPtr(other.m_prevPtr)
{
}

template<typename T>
inline DNode<T>::~DNode()
{
	;
}

template<typename T>
inline T& DNode<T>::value()
{
	return m_Data;
}

template<typename T>
inline const T& DNode<T>::value() const
{
	return m_Data;
}

template<typename T>
inline DNode<T>* DNode<T>::next() const
{
	return m_nextPtr;
}

template<typename T>
inline DNode<T>* DNode<T>::prev() const
{
	return m_prevPtr;
}

template<typename T>
inline void DNode<T>::setValue(const T& val)
{
	m_Data = val;
}

template<typename T>
inline void DNode<T>::setNext(DNode<T>* next_ptr)
{
	m_nextPtr = next_ptr;
}

template<typename T>
inline void DNode<T>::setPrev(DNode<T>* Prev_ptr)
{
	m_prevPtr = Prev_ptr;
}

template<typename T>
inline DNode<T>& DNode<T>::operator=(const DNode& other)
{
	if (&other == this)
		return *this;
	this->m_Data = other.m_Data;
	this->m_nextPtr = other.m_nextPtr;
	this->m_prevPtr = other.m_prevPtr;

	return *this;
}

template<typename T>
inline DNode<T>* DNode<T>::Create_Node(const T& val, DNode<T>* next, DNode<T>* prev)
{
	return new DNode<T>(val, next, prev);
}




// ------------- Doubly List

template<typename T>
class DoublyList {
public:

	class Iterator {
	public:

		Iterator(DNode<T>* node);

		T& operator*() const;
		

		typename DoublyList<T>::Iterator& operator++();

		typename DoublyList<T>::Iterator operator++(int);

		typename DoublyList<T>::Iterator& operator--();

		typename DoublyList<T>::Iterator operator--(int);

		bool operator==(const typename DoublyList<T>::Iterator& other) const;

		bool operator!=(const typename DoublyList<T>::Iterator& other) const;

		DNode<T>* getNode();
		
	private:
		
		DNode<T>* m_node;
	};


	//create and delete
	DoublyList();

	DoublyList(const DoublyList<T>& other);
	DoublyList(mVector<T>& other);

	~DoublyList();


	//getter

	size_t size() const;
	bool empty() const;
	T& front() const;
	T& back() const;

	typename DoublyList<T>::Iterator begin() const;

	typename DoublyList<T>::Iterator end() const;

	typename DoublyList<T>::Iterator find(const T &elem);
	//upd
	void clear();
	typename DoublyList<T>::Iterator insertAfter(typename DoublyList<T>::Iterator it, const T& elem);
	typename DoublyList<T>::Iterator insertbefore(typename DoublyList<T>::Iterator it, const T& elem);
	void remove(typename DoublyList<T>::Iterator it);
	typename DoublyList<T>::Iterator push_back(const T& elem);
	typename DoublyList<T>::Iterator push_front(const T& elem);
	void pop_front();
	void pop_back();

	//operator
	DoublyList<T>& operator = (const DoublyList<T>& other);
private:
	size_t m_size;
	DNode<T>* m_head_dummy;
	DNode<T>* m_tail_dummy;

};

template<typename T>
inline DoublyList<T>::Iterator::Iterator(DNode<T>* node)
	:m_node(node)
{
	;
}

template<typename T>
inline T& DoublyList<T>::Iterator::operator*() const{
	return m_node->value();
}

template<typename T>
inline DNode<T>* DoublyList<T>::Iterator::getNode()
{
	return m_node;
}


template<typename T>
inline DoublyList<T>::Iterator& DoublyList<T>::Iterator::operator++(){
	
	m_node = m_node->next();
	return *this;

}
template<typename T>
inline DoublyList<T>::Iterator DoublyList<T>::Iterator::operator++(int) {

	DoublyList<T>::Iterator tmp(m_node);
	m_node = m_node->next();
	return tmp;

}
template<typename T>
inline DoublyList<T>::Iterator& DoublyList<T>::Iterator::operator--() {

	m_node = m_node->prev();
	return *this;

}
template<typename T>
inline DoublyList<T>::Iterator DoublyList<T>::Iterator::operator--(int) {
	
	DoublyList<T>::Iterator tmp(m_node);
	m_node = m_node->prev();
	return tmp;

}

template<typename T>
inline bool DoublyList<T>::Iterator::operator==(const typename DoublyList<T>::Iterator& other) const
{
	return m_node == other.m_node;
}

template<typename T>
inline bool DoublyList<T>::Iterator::operator!=(const typename DoublyList<T>::Iterator& other) const
{
	return m_node != other.m_node;
}

template<typename T>
inline DoublyList<T>::DoublyList()
	:m_size(0)
{
	m_head_dummy = new DNode<T>();
	m_tail_dummy = new DNode<T>();

	m_head_dummy->setNext(m_tail_dummy);
	m_tail_dummy->setPrev(m_head_dummy);
}

template<typename T>
inline DoublyList<T>::DoublyList(const DoublyList<T>& other)
{
	m_head_dummy = new DNode<T>();
	m_tail_dummy = new DNode<T>();

	m_head_dummy->setNext(m_tail_dummy);
	m_tail_dummy->setPrev(m_head_dummy);
	for (T& elem : other)
		this->push_back(elem);
}

template<typename T>
DoublyList<T>::DoublyList(mVector<T> &other)
	: DoublyList() // initialize dummy head/tail like default constructor
{
	for (auto& p : other) {
		this->push_back(p);
	}
}

template<typename T>
inline DoublyList<T>::~DoublyList()
{
	this->clear();
	delete m_head_dummy;
	delete m_tail_dummy;
}

template<typename T>
inline size_t DoublyList<T>::size() const { return m_size; }

template<typename T>
inline bool DoublyList<T>::empty() const { return m_size == 0; }

template<typename T>
inline T& DoublyList<T>::front() const { return m_head_dummy->next()->value(); }

template<typename T>
inline T& DoublyList<T>::back() const { return m_tail_dummy->prev()->value(); }

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::begin() const
{
	return DoublyList<T>::Iterator(m_head_dummy->next());
}

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::end() const
{
	return DoublyList<T>::Iterator(m_tail_dummy);
}

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::find(const T &elem) {
	DNode<T>* cur = m_head_dummy->next();
	while (cur != m_tail_dummy && cur->value() != elem) {
		cur = cur->next();
	}
	return Iterator(cur);
}
template<typename T>
inline void DoublyList<T>::clear()
{
	DNode<T>* cur = m_head_dummy->next();
	while (cur != m_tail_dummy) {
		auto tmp = cur->next();
		delete cur;
		cur = tmp;
	}
	m_head_dummy->setNext(m_tail_dummy);
	m_tail_dummy->setPrev(m_head_dummy);
	m_size = 0;
}

template<typename T>
inline DoublyList<T>& DoublyList<T>::operator=(const DoublyList<T>& other)
{
	this->clear();

	for (T& elem : other)
		this->push_back(elem);
	return *this;
}

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::insertAfter(typename DoublyList<T>::Iterator it, const T& elem)
{
	DNode<T>* prev = it.getNode();
	DNode<T>* ne = new DNode<T>(elem , prev->next() , prev);
	prev->setNext(ne);
	prev->next()->setPrev(ne);
	m_size++;
	return DoublyList<T>::Iterator(ne);
	
}

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::insertbefore(typename DoublyList<T>::Iterator it, const T& elem)
{
	DNode<T>* nxt = it.getNode();
	DNode<T>* ne = new DNode<T>(elem, nxt, nxt->prev());
	nxt->prev()->setNext(ne);
	nxt->setPrev(ne);
	m_size++;
	return DoublyList<T>::Iterator(ne);
}

template<typename T>
inline void DoublyList<T>::remove(typename DoublyList<T>::Iterator it)
{
	DNode<T>* prev = it.getNode()->prev();
	DNode<T>* nxt = it.getNode()->next();
	delete it.getNode();
	prev->setNext(nxt);
	nxt->setPrev(prev);
	m_size--;
}

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::push_back(const T& elem)
{
	DNode<T>* ne = new DNode<T>(elem, m_tail_dummy, m_tail_dummy->prev());
	ne->next()->setPrev(ne);
	ne->prev()->setNext(ne);
	m_size++;
	return Iterator(ne);
}

template<typename T>
inline typename DoublyList<T>::Iterator DoublyList<T>::push_front(const T& elem)
{
	DNode<T>* ne = new DNode<T>(elem, m_head_dummy->next(), m_head_dummy);
	ne->next()->setPrev(ne);
	ne->prev()->setNext(ne);
	m_size++;
	return Iterator(ne);
}

template<typename T>
inline void DoublyList<T>::pop_front()
{
	if (m_size == 0)
		throw std::runtime_error("pop called on empty doubly list");
	DNode<T>* rm = m_head_dummy->next();
	rm->next()->setPrev(rm->prev());
	rm->prev()->setNext(rm->next());
	m_size--;
	delete rm;
}

template<typename T>
inline void DoublyList<T>::pop_back()
{
	if (m_size == 0)
		throw std::runtime_error("pop called on empty doubly list");
	DNode<T>* rm = m_tail_dummy->prev();
	rm->next()->setPrev(rm->prev());
	rm->prev()->setNext(rm->next());
	m_size--;
	delete rm;
}
