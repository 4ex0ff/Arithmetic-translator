#ifndef SYNTAX_ANALYZER_HPP
#define SYNTAX_ANALYZER_HPP

#include <string>

#include "Token.hpp"
#include "Errors.hpp"
#include "vector.hpp"

class SyntaxAnalyzer {
public:
	// Валидация токенного потока конечным автоматом
	void validate(const Vector<Token>& tokens);
};

#endif
