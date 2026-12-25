#ifndef __Stack_H__
#define __Stack_H__

#include "vector.hpp"

template <typename T>
class Stack {
private:
	Vector<T> data;

public:
	// Конструкторы
	Stack() = default;

	// Добавление
	void push(const T& value) {
		data.push_back(value);
	}

	void push(T&& value) {
		data.push_back(std::move(value));
	}

	// Удаление
	void pop() {
		if (data.size() == 0) {
			throw std::out_of_range("Stack is empty");
		}
		data.pop_back();
	}

	// Доступ к вершине
	T top() const {
		if (data.size() == 0) {
			throw std::out_of_range("Stack is empty");
		}
		return data.back();
	}

	T& top() {
		if (data.size() == 0) {
			throw std::out_of_range("Stack is empty");
		}
		return data.back();
	}

	// Запросы
	bool empty() const {
		return data.size() == 0;
	}

	void clear() {
		data.resize(0);
	}

	size_t size() const {
		return data.size();
	}

	// Обмен
	void swap(Stack& other) noexcept {
		data.swap(other.data);
	}
};

#endif
