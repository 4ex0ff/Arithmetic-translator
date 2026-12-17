#include "Evaluator.hpp"

#include <cmath>
#include "stack.hpp"

double Evaluator::evaluate(const Vector<Token>& postfixTokens) {
	Stack<double> values;

	for (size_t i = 0; i < postfixTokens.size(); ++i) {
		Token token = postfixTokens[i];

		if (token.type == TokenType::NUMBER) {
			values.push(token.numericValue);
		}
		else if (token.type == TokenType::PLUS || token.type == TokenType::MINUS || token.type == TokenType::MULTIPLY || token.type == TokenType::DIVIDE || token.type == TokenType::POW) {
			if (values.size() < 2) {
				throw EvaluationError("Insufficient operands for operation");
			}

			double rhs = values.top();
			values.pop();
			double lhs = values.top();
			values.pop();

			double result = 0.0;
			switch (token.type) {
			case TokenType::PLUS:
				result = lhs + rhs;
				break;
			case TokenType::MINUS:
				result = lhs - rhs;
				break;
			case TokenType::MULTIPLY:
				result = lhs * rhs;
				break;
			case TokenType::DIVIDE:
				if (std::abs(rhs) < 1e-12) {
					throw EvaluationError("Division by zero");
				}
				result = lhs / rhs;
				break;
			case TokenType::POW:
				result = std::pow(lhs, rhs);
				break;
			default:
				break;
			}
			values.push(result);
		}
	}

	if (values.size() != 1) {
		throw EvaluationError("Invalid expression: stack does not contain exactly one value");
	}

	return values.top();
}
