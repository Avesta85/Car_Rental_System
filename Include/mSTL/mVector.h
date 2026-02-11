#pragma once
#include <stdexcept>

template<typename T>
class mVector {

public:
	// create and delete;
	mVector();
	mVector(size_t size_);
	mVector(const mVector<T>& other);
	//mVector(mVector<T>&& other) noexcept;
	~mVector();

	//getter
	size_t size() const;
	size_t capacity() const;
	
	T* begin();
	T* end();
	
	T& at(size_t index);
	T& back();
	//upd
	
	void reserve(size_t size_);
	void resize(size_t size_);
	void clear();

	void push_back(const T& element);
	void pop_back();
	
	void smart_shrink();

	// operator
	mVector<T>& operator=(const mVector<T>& other);
	//mVector<T>& operator=(mVector<T>&& other) noexcept;
	T& operator [](size_t index);
	T& operator [](size_t index) const;


private:
	size_t m_size;
	size_t m_capacity;
	T* m_container;
};

// functon body : 

template<typename T>
inline mVector<T>::mVector()
	:m_size(0),m_capacity(4)
{
	m_container = new T[4];
}

template<typename T>
inline mVector<T>::mVector(size_t size_)
	: m_size(0), m_capacity(size_)
{
	m_container = new T[size_];
}

template<typename T>
inline mVector<T>::mVector(const mVector<T>& other)
	:m_size(other.m_size),m_capacity(other.m_capacity)
{
	m_container = new T[m_capacity];
	for (size_t i = 0; i < m_size; i++) {
		m_container[i] = other.m_container[i];
	}
}

template<typename T>
inline mVector<T>::~mVector()
{
	delete[] m_container;
}

template<typename T>
inline size_t mVector<T>::size() const
{
	return m_size;
}

template<typename T>
inline size_t mVector<T>::capacity() const
{
	return m_capacity;
}

template<typename T>
inline T* mVector<T>::begin()
{
	return m_container;
}

template<typename T>
inline T* mVector<T>::end()
{
	return m_container + m_size;
}

template<typename T>
inline T& mVector<T>::at(size_t index)
{
	if (index >= m_size)
		throw std::out_of_range("Index out of bounds");
	
	return m_container[index];
}

template<typename T>
T & mVector<T>::back() {
	if (m_size > 0 )
		return m_container[m_size-1];
	throw std::out_of_range("Index out of bounds");
}

template<typename T>
inline void mVector<T>::reserve(size_t size_)
{
	m_capacity = (size_ < 4)? 4 :size_;
	T* tmp = new T[m_capacity];
	for (size_t i = 0; i < m_size; i++)
		tmp[i] = m_container[i];
	
	delete[] m_container;
	m_container = tmp;
}

template<typename T>
inline void mVector<T>::resize(size_t size_)
{
	if (size_ >= m_capacity)
		reserve(size_);
	
	m_size = size_;
}

template<typename T>
inline void mVector<T>::clear()
{
	m_size = 0;
	m_capacity = 4;
	delete[] m_container;
	m_container = new T[4];
}

template<typename T>
inline void mVector<T>::push_back(const T& element)
{
	if (m_size >= m_capacity)
		reserve(2 * m_capacity);
	m_container[m_size++] = element;
}

template<typename T>
inline void mVector<T>::pop_back()
{
	m_size--;
}

template<typename T>
inline void mVector<T>::smart_shrink()
{
	if ( m_size < (m_capacity/2)-1) {
		m_capacity = m_capacity / 2;
		T* tmp = new T[m_capacity];
		for (size_t i = 0; i < m_size; i++)
			tmp[i] = m_container[i];

		delete[] m_container;
		m_container = tmp;
	}
}

template<typename T>
inline mVector<T>& mVector<T>::operator=(const mVector<T>& other)
{
	if (this== &other)
		return *this;

	m_capacity = other.m_capacity;
	m_size = other.m_size;
	
	delete[] m_container;
	
	m_container = new T[m_capacity];

	for (size_t i = 0; i < m_size; i++)
		m_container[i] = other.m_container[i];

	return *this;
}

template<typename T>
inline T& mVector<T>::operator[](size_t index)
{
	return m_container[index];
}

template<typename T>
T & mVector<T>::operator[](size_t index) const {
	return m_container[index];
}
