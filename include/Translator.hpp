#ifndef TRANSLATOR_HPP
#define TRANSLATOR_HPP

#include <string>

#include "LexicalAnalyzer.hpp"
#include "SyntaxAnalyzer.hpp"
#include "PostfixConverter.hpp"
#include "Evaluator.hpp"
#include "Errors.hpp"

class Translator {
public:
	// Перевод и вычисление арифметического выражения через все 4 этапа конвейера
	double translate(const std::string& expression);
};

#endif
