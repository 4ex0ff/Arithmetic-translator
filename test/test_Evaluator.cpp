#include <gtest/gtest.h>

#include "Evaluator.hpp"
#include "Token.hpp"
#include "TokenType.hpp"
#include "vector.hpp"

static Vector<Token> make_tokens(std::initializer_list<Token> init) {
	Vector<Token> tokens;
	for (const auto& t : init) {
		tokens.push_back(t);
	}
	return tokens;
}

TEST(Evaluator, addition) {
	Evaluator evaluator;

	// 2 + 3
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::NUMBER, "3", 3.0, 1 },
		Token{ TokenType::PLUS, "+", 0.0, 2 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 5.0);
}

TEST(Evaluator, subtraction) {
	Evaluator evaluator;

	// 6 - 1
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "6", 6.0, 0 },
		Token{ TokenType::NUMBER, "1", 1.0, 1 },
		Token{ TokenType::MINUS, "-", 0.0, 2 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 5.0);
}

TEST(Evaluator, multiplication) {
	Evaluator evaluator;

	// 2 * 3
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::NUMBER, "3", 3.0, 1 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 2 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 6.0);
}

TEST(Evaluator, division) {
	Evaluator evaluator;

	// 8 / 2
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "8", 8.0, 0 },
		Token{ TokenType::NUMBER, "2", 2.0, 1 },
		Token{ TokenType::DIVIDE, "/", 0.0, 2 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 4.0);
}

TEST(Evaluator, division_by_zero) {
	Evaluator evaluator;

	// 5 / 0
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "5", 5.0, 0 },
		Token{ TokenType::NUMBER, "0", 0.0, 1 },
		Token{ TokenType::DIVIDE, "/", 0.0, 2 },
	});

	EXPECT_THROW(evaluator.evaluate(tokens), EvaluationError);
}

TEST(Evaluator, complex_expression) {
	Evaluator evaluator;

	// 23.12 + 3.16 * (8 + 0)
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "23.12", 23.12, 0 },
		Token{ TokenType::NUMBER, "3.16", 3.16, 1 },
		Token{ TokenType::NUMBER, "8", 8.0, 2 },
		Token{ TokenType::NUMBER, "0", 0.0, 3 },
		Token{ TokenType::PLUS, "+", 0.0, 4 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 5 },
		Token{ TokenType::PLUS, "+", 0.0, 6 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 48.4);
}

TEST(Evaluator, power_simple) {
	Evaluator evaluator;

	// 2 ^ 3
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::NUMBER, "3", 3.0, 1 },
		Token{ TokenType::POW, "^", 0.0, 2 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 8.0);
}

TEST(Evaluator, power_right_associativity) {
	Evaluator evaluator;

	// 2 ^ 3 ^ 2
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::NUMBER, "3", 3.0, 1 },
		Token{ TokenType::NUMBER, "2", 2.0, 2 },
		Token{ TokenType::POW, "^", 0.0, 3 },
		Token{ TokenType::POW, "^", 0.0, 4 },
	});

	EXPECT_DOUBLE_EQ(evaluator.evaluate(tokens), 512.0);
}
