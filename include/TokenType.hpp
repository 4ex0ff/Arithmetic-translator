#ifndef TOKEN_TYPE_HPP
#define TOKEN_TYPE_HPP

#include <cstddef>

// Перечисление типов токенов
enum class TokenType {
	NUMBER,
	PLUS,
	MINUS,
	MULTIPLY,
	DIVIDE,
	LEFT_PAREN,
	RIGHT_PAREN,
	POW,
	END
};

// Классы токенов для синтаксического анализатора
enum class TokenClass {
	OPERAND,
	OPERATOR,
	LEFT_PAREN,
	RIGHT_PAREN,
	END
};

// Классификация токена по типу
inline TokenClass classify(TokenType type) {
	switch (type) {
	case TokenType::NUMBER:      return TokenClass::OPERAND;
	case TokenType::PLUS:
	case TokenType::MINUS:
	case TokenType::MULTIPLY:
	case TokenType::DIVIDE:
	case TokenType::POW:         return TokenClass::OPERATOR;
	case TokenType::LEFT_PAREN:  return TokenClass::LEFT_PAREN;
	case TokenType::RIGHT_PAREN: return TokenClass::RIGHT_PAREN;
	case TokenType::END:         return TokenClass::END;
	}
	return TokenClass::END;
}

// Ассоциативность оператора
enum class Associativity {
	LEFT,
	RIGHT
};

// Метаданные об операторе
struct OperatorInfo {
	int priority;
	size_t arity;
	Associativity associativity;
};

// Проверка, является ли тип токена оператором
inline bool isOperator(TokenType type) {
	switch (type) {
	case TokenType::PLUS:
	case TokenType::MINUS:
	case TokenType::MULTIPLY:
	case TokenType::DIVIDE:
	case TokenType::POW:
		return true;
	default:
		return false;
	}
}

// Получение метаданных об операторе
inline OperatorInfo getOperatorInfo(TokenType type) {
	switch (type) {
	case TokenType::PLUS:
	case TokenType::MINUS:
		return OperatorInfo{ 1, 2, Associativity::LEFT };
	case TokenType::MULTIPLY:
	case TokenType::DIVIDE:
		return OperatorInfo{ 2, 2, Associativity::LEFT };
	case TokenType::POW:
		return OperatorInfo{ 3, 2, Associativity::RIGHT };
	default:
		return OperatorInfo{ 0, 0, Associativity::LEFT };
	}
}

#endif
