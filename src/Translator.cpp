#include "Translator.hpp"

double Translator::translate(const std::string& expression) {
	LexicalAnalyzer lexer;
	SyntaxAnalyzer syntax;
	PostfixConverter converter;
	Evaluator evaluator;

	auto tokens = lexer.tokenize(expression);
	syntax.validate(tokens);
	auto rpn = converter.toPostfix(tokens);
	return evaluator.evaluate(rpn);
}
