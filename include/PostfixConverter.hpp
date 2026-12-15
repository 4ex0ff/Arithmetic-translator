#ifndef POSTFIX_CONVERTER_HPP
#define POSTFIX_CONVERTER_HPP

#include "Token.hpp"
#include "TokenType.hpp"
#include "vector.hpp"
#include "stack.hpp"

class PostfixConverter {
public:
	// Преобразование инфиксной записи в обратную польскую
	Vector<Token> toPostfix(const Vector<Token>& infixTokens);
};

#endif
