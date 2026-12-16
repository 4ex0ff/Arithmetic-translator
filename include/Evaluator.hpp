#ifndef EVALUATOR_HPP
#define EVALUATOR_HPP

#include "Token.hpp"
#include "Errors.hpp"
#include "vector.hpp"

class Evaluator {
public:
	// Вычисление выражения
	double evaluate(const Vector<Token>& postfixTokens);
};

#endif
