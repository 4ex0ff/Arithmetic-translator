#include <gtest/gtest.h>

#include "LexicalAnalyzer.hpp"
#include "SyntaxAnalyzer.hpp"
#include "PostfixConverter.hpp"
#include "Evaluator.hpp"
#include "Errors.hpp"

static double evaluate_full_pipeline(const std::string& expr) {
	LexicalAnalyzer lexer;
	SyntaxAnalyzer syntax;
	PostfixConverter converter;
	Evaluator evaluator;

	auto tokens = lexer.tokenize(expr);
	syntax.validate(tokens);
	auto rpn = converter.toPostfix(tokens);
	return evaluator.evaluate(rpn);
}

TEST(Pipeline, full_pipeline_example) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("23.12 + 3.16 * (8 + 0)"), 48.4);
}

TEST(Pipeline, parenthesized_multiplication) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("(1+2)*(3+4)"), 21.0);
}

TEST(Pipeline, mixed_operators) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("10 / 2 + 3 * 4"), 17.0);
}

TEST(Pipeline, nested_parentheses) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("((2+3))"), 5.0);
}

TEST(Pipeline, single_number) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("42"), 42.0);
}

TEST(Pipeline, power_expression) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("2 ^ 3"), 8.0);
}

TEST(Pipeline, power_right_associativity) {
	EXPECT_DOUBLE_EQ(evaluate_full_pipeline("2 ^ 2 ^ 2"), 16.0);
}
