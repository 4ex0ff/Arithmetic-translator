#ifndef ERRORS_HPP
#define ERRORS_HPP

#include <stdexcept>
#include <string>

// Ошибка лексического анализа
class LexicalError : public std::runtime_error {
public:
	explicit LexicalError(const std::string& message) : std::runtime_error(message) {}
};

// Ошибка синтаксического анализа
class SyntaxError : public std::runtime_error {
public:
	explicit SyntaxError(const std::string& message) : std::runtime_error(message) {}
};

// Ошибка вычисления
class EvaluationError : public std::runtime_error {
public:
	explicit EvaluationError(const std::string& message) : std::runtime_error(message) {}
};

#endif
