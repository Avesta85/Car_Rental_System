#pragma once
#include <stdexcept>

// -------------Forward Node

template<typename T>
class FNode {

public:
	//create and delete

	FNode();
	FNode(const T& value, FNode<T>* next = nullptr);
	FNode(const FNode& other);
	~FNode();

	//getter
	T& value();
	const T& value() const;

	FNode<T>* next() const;
	//setter

	void setValue(const T& val);

	void setNext(FNode<T>* next_ptr);

	// operator

	FNode<T>& operator =(const FNode& other);

	//Static

	static FNode<T>* Create_Node(const T& val = T(), FNode<T>* next = nullptr);

private:

	T m_Data;

	FNode<T>* m_nextPtr;
};

template<typename T>
inline FNode<T>::FNode()
	:m_Data(), m_nextPtr(nullptr)
{
	;
}

template<typename T>
inline FNode<T>::FNode(const T& value, FNode<T>* next)
	:m_Data(value), m_nextPtr(next)
{
	;
}

template<typename T>
inline FNode<T>::FNode(const FNode& other)
	:m_Data(other.m_Data), m_nextPtr(other.m_nextPtr)
{
	;
}

template<typename T>
inline FNode<T>::~FNode()
{
	;
}

template<typename T>
inline T& FNode<T>::value()
{
	return m_Data;
}

template<typename T>
inline const T& FNode<T>::value() const
{
	return m_Data;
}

template<typename T>
inline FNode<T>* FNode<T>::next() const
{
	return m_nextPtr;
}

template<typename T>
inline void FNode<T>::setValue(const T& val)
{
	m_Data = val;
}

template<typename T>
inline void FNode<T>::setNext(FNode<T>* next_ptr)
{
	m_nextPtr = next_ptr;
}

template<typename T>
inline FNode<T>& FNode<T>::operator=(const FNode& other)
{
	if (&other == this)
		return *this;

	m_Data = other.m_Data;
	m_nextPtr = other.m_nextPtr;
	return *this;
}

template<typename T>
inline FNode<T>* FNode<T>::Create_Node(const T& val, FNode<T>* next)
{
	FNode<T>* _node = new FNode<T>(val, next);
	return _node;
}


// ------------- Forward List

template<typename T>
class ForwardList {
public:

	//iterator
	class Iterator {
	public:
		Iterator(FNode<T>* node);

		T& operator*() const;

		FNode<T>* getNode();

		ForwardList<T>::Iterator& operator++();

		ForwardList<T>::Iterator operator++(int);

		bool operator==(const ForwardList<T>::Iterator& other) const;

		bool operator!=(const ForwardList<T>::Iterator& other) const;


	private:
		FNode<T>* m_node;
	};


	//create and delete
	ForwardList();

	ForwardList(const ForwardList<T>& other);

	~ForwardList();


	//getter

	size_t size() const;
	bool empty() const;
	T& front() const;
	T& back() const;

	ForwardList<T>::Iterator begin() const;

	ForwardList<T>::Iterator end() const;

	ForwardList<T>::Iterator find(const T& elem);
	//upd

	void insertAfter(ForwardList<T>::Iterator it, const T& elem);
	void removeAfter(ForwardList<T>::Iterator it);
	void push_back(const T& elem);
	void push_front(const T& elem);
	void clear();

	//operator
	ForwardList<T>& operator = (const ForwardList<T>& other);
private:
	size_t m_size;
	FNode<T>* m_dummy;
	FNode<T>* m_tail;

};

template<typename T>
inline ForwardList<T>::Iterator::Iterator(FNode<T>* node)
	:m_node(node)
{

}

template<typename T>
inline T& ForwardList<T>::Iterator::operator*() const
{
	return m_node->value();
}

template<typename T>
inline FNode<T>* ForwardList<T>::Iterator::getNode()
{
	return this->m_node;
}

template<typename T>
inline typename ForwardList<T>::Iterator& ForwardList<T>::Iterator::operator++()
{
	if (m_node)
		this->m_node = m_node->next();
	return *this;
}

template<typename T>
inline typename ForwardList<T>::Iterator ForwardList<T>::Iterator::operator++(int)
{
	auto copy = ForwardList<T>::Iterator(*this);
	if (m_node)
		this->m_node = m_node->next();
	return copy;
}

template<typename T>
inline bool ForwardList<T>::Iterator::operator==(const ForwardList<T>::Iterator& other) const
{
	return this->m_node == other.m_node;
}

template<typename T>
inline bool ForwardList<T>::Iterator::operator!=(const ForwardList<T>::Iterator& other) const
{
	return this->m_node != other.m_node;
}

template<typename T>
inline ForwardList<T>::ForwardList()
	:m_size(0)
{
	m_dummy = FNode<T>::Create_Node();
	m_tail = m_dummy;
}

template<typename T>
inline ForwardList<T>::ForwardList(const ForwardList<T>& other)
	:m_size(0)
{
	m_dummy = FNode<T>::Create_Node();
	m_tail = m_dummy;
	for (auto it = other.begin(); it != other.end(); ++it)
	{
		this->push_back(*it);
	}
}

template<typename T>
inline ForwardList<T>::~ForwardList()
{
	this->clear();
	delete m_dummy;
}

template<typename T>
inline size_t ForwardList<T>::size() const
{
	return m_size;
}

template<typename T>
inline bool ForwardList<T>::empty() const
{
	return m_size == 0;
}

template<typename T>
inline T& ForwardList<T>::front() const
{
	if (m_dummy->next() != nullptr)
		return m_dummy->next()->value();
	throw std::runtime_error("Forward list is empty");
}

template<typename T>
inline T& ForwardList<T>::back() const
{
	if (m_tail != m_dummy)
		return m_tail->value();
	throw std::runtime_error("Forward list is empty");
}

template<typename T>
inline typename ForwardList<T>::Iterator ForwardList<T>::begin() const
{
	return ForwardList<T>::Iterator(m_dummy->next());
}

template<typename T>
inline typename ForwardList<T>::Iterator ForwardList<T>::end() const
{
	return ForwardList<T>::Iterator(nullptr);
}

template<typename T>
inline typename ForwardList<T>::Iterator ForwardList<T>::find(const T& elem)
{
	auto cur = m_dummy->next();
	while (cur != nullptr)
	{
		if (cur->value() == elem)
			return Iterator(cur);
		
		cur = cur->next();
	}
	return end();
}

template<typename T>
inline void ForwardList<T>::insertAfter(ForwardList<T>::Iterator it, const T& elem)
{
	FNode<T>* prev = it.getNode();
	
	if (prev != nullptr)
	{
		FNode<T>* newNode = FNode<T>::Create_Node(elem, prev->next());
		
		prev->setNext(newNode);
		
		if (prev == m_tail)
			m_tail = newNode;
		
		m_size++;
	}
}

template<typename T>
inline void ForwardList<T>::removeAfter(ForwardList<T>::Iterator it)
{
	FNode<T>* prev = it.getNode();
	if (prev != nullptr && prev->next() != nullptr)
	{
		FNode<T>* toDelete = prev->next();
		prev->setNext(toDelete->next());
		if (toDelete == m_tail)
			m_tail = prev;
		
		delete toDelete;
		
		m_size--;
	}
}

template<typename T>
inline void ForwardList<T>::push_back(const T& elem)
{
	FNode<T>* newNode = FNode<T>::Create_Node(elem, nullptr);
	m_tail->setNext(newNode);
	m_tail = newNode;

	m_size++;
}

template<typename T>
inline void ForwardList<T>::push_front(const T& elem)
{
	FNode<T>* newNode = FNode<T>::Create_Node(elem, m_dummy->next());
	m_dummy->setNext(newNode);
	if (m_tail == m_dummy)
		m_tail = newNode;

	m_size++;
}

template<typename T>
inline void ForwardList<T>::clear()
{
	FNode<T>* cur = m_dummy->next();

	while (cur != nullptr)
	{
		FNode<T>* tmp = cur->next();
		delete cur;
		cur = tmp;
	}

	m_dummy->setNext(nullptr);
	m_tail = m_dummy;
	m_size = 0;
}

template<typename T>
inline ForwardList<T>& ForwardList<T>::operator=(const ForwardList<T>& other)
{
	if (&other == this)
		return *this;

	this->clear();
	for (auto it = other.begin(); it != other.end(); ++it)
	{
		this->push_back(*it);
	}
	return *this;
}