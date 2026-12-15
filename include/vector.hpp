#ifndef __Vector_H__
#define __Vector_H__

#include <stdexcept>
#include <algorithm>
#include <utility>

template <typename T>
class Vector {
private:
	size_t sz = 0;
	size_t cap = 0;
	T* data = nullptr;
	static inline double FACTOR = 1.3;

public:
	// Итератор
	class iterator {
	private:
		T* cur = nullptr;
	public:
		iterator(T* cur) {
			this->cur = cur;
		}

		T& operator *() const {
			return *cur;
		}

		bool operator !=(const iterator& it) const {
			return cur != it.cur;
		}

		iterator& operator ++() {
			cur += 1;
			return *this;
		}

		iterator operator ++(int) {
			iterator tmp(*this);
			cur += 1;
			return tmp;
		}
	};

	inline iterator begin() {
		return iterator(data);
	}

	inline iterator end() {
		return iterator(data + sz);
	}

	// Конструкторы
	Vector() = default;

	Vector(size_t size, T value) : sz(size), cap(size * FACTOR) {
		data = new T[cap];
		for (size_t i = 0; i < sz; i++) {
			data[i] = value;
		}
	}

	Vector(size_t size, const T* arr) : sz(size), cap(size* FACTOR) {
		data = new T[cap];
		for (size_t i = 0; i < sz; i++) {
			data[i] = arr[i];
		}
	}

	// Правило 5
	Vector(const Vector& v) : sz(v.sz), cap(v.sz* FACTOR) {
		data = new T[cap];
		std::copy(v.data, v.data + v.sz, data);
	}

	Vector(Vector&& v) : sz(v.sz), cap(v.cap), data(v.data) {
		v.sz = 0;
		v.cap = 0;
		v.data = nullptr;
	}

	~Vector() {
		delete[] data;
	}

	Vector& operator = (const Vector& v) {
		if (&v == this) {
			return *this;
		}
		Vector tmp(v);
		this->swap(tmp);
		return *this;
	}

	Vector& operator = (Vector&& v) {
		if (&v == this) {
			return *this;
		}
		delete[] data;
		sz = v.sz;
		cap = v.cap;
		data = v.data;
		v.sz = 0;
		v.cap = 0;
		v.data = nullptr;
		return *this;
	}

	// Доступ к данным
	inline T operator [] (size_t i) const {
		return data[i];
	}

	inline T& operator [] (size_t i) {
		return data[i];
	}

	inline size_t size() const {
		return sz;
	}

	inline size_t capacity() const {
		return cap;
	}

	T at(size_t i) const {
		if (i >= sz) throw std::out_of_range("Index is out of range");
		return data[i];
	}

	T& at(size_t i) {
		if (i >= sz) throw std::out_of_range("Index is out of range");
		return data[i];
	}

	T front() const {
		if (sz == 0) throw std::out_of_range("Array is empty");
		return data[0];
	}

	T& front() {
		if (sz == 0) throw std::out_of_range("Array is empty");
		return data[0];
	}

	T back() const {
		if (sz == 0) throw std::out_of_range("Array is empty");
		return data[sz - 1];
	}

	T& back() {
		if (sz == 0) throw std::out_of_range("Array is empty");
		return data[sz - 1];
	}

	// Работа с размером и памятью
	void resize(size_t newSize) {
		if (newSize == 0) {
			sz = 0;
			cap = 0;
			delete[] data;
			data = nullptr;
			return;
		}

		if (newSize > cap) {
			cap = newSize * FACTOR;
			T* newData = new T[cap];
			std::copy(data, data + sz, newData);
			for (size_t i = sz; i < newSize; i++) {
				newData[i] = T();
			}
			delete[] data;
			data = newData;
			sz = newSize;
			return;
		}
		else if (newSize > sz) {
			for (size_t i = sz; i < newSize; i++) {
				data[i] = T();
			}
			sz = newSize;
			return;
		}
		else {
			sz = newSize;
		}
	}

	void reserve(size_t newCap) {
		if (newCap > cap) {
			T* newData = new T[newCap];
			std::copy(data, data + sz, newData);
			delete[] data;
			data = newData;
			cap = newCap;
			return;
		}
	}

	// Добавление и удаление элементов
	void push_back(const T& value) {
		if (sz < cap) {
			data[sz] = value;
			sz++;
		}
		else {
			this->resize(sz + 1);
			data[sz - 1] = value;
		}
	}

	void pop_back() {
		if (sz == 0) throw std::out_of_range("Array is empty");
		sz--;
	}

	void insert(size_t pos, T value) {
		if (pos > sz) throw std::out_of_range("Index is out of range");

		size_t oldSize = sz;
		if (sz == cap) {
			resize(sz + 1);
		}
		for (size_t i = oldSize; i > pos; i--) {
			data[i] = data[i - 1];
		}
		data[pos] = value;
		sz = oldSize + 1;
	}

	void erase(size_t pos) {
		if (pos >= sz) throw std::out_of_range("Index is out of range");

		if (pos < sz - 1) {
			for (size_t i = pos; i < sz - 1; i++) {
				data[i] = data[i + 1];
			}
		}
		sz--;
	}

	void swap(Vector& v) noexcept {
		std::swap(this->data, v.data);
		std::swap(this->sz, v.sz);
		std::swap(this->cap, v.cap);
	}
};

#endif