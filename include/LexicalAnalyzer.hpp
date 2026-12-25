#ifndef LEXICAL_ANALYZER_HPP
#define LEXICAL_ANALYZER_HPP

#include <string>

#include "Token.hpp"
#include "Errors.hpp"
#include "vector.hpp"

class LexicalAnalyzer {
public:
	// Лексический анализ строки выражения в вектор токенов (конечный автомат)
	Vector<Token> tokenize(const std::string& expression);
};

#endif
