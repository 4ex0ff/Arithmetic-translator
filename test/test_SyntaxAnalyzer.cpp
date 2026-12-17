#include <gtest/gtest.h>

#include "SyntaxAnalyzer.hpp"
#include "Token.hpp"
#include "TokenType.hpp"
#include "Errors.hpp"
#include "vector.hpp"

static Vector<Token> make_tokens(std::initializer_list<Token> init) {
	Vector<Token> tokens;
	for (const auto& t : init) {
		tokens.push_back(t);
	}
	return tokens;
}

TEST(SyntaxAnalyzer, valid_nested_expression) {
	SyntaxAnalyzer analyzer;

	// (1 + 2) * 3
	auto tokens = make_tokens({
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 0 },
		Token{ TokenType::NUMBER, "1", 1.0, 1 },
		Token{ TokenType::PLUS, "+", 0.0, 2 },
		Token{ TokenType::NUMBER, "2", 2.0, 3 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 4 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 5 },
		Token{ TokenType::NUMBER, "3", 3.0, 6 },
	});

	ASSERT_NO_THROW(analyzer.validate(tokens));
}

TEST(SyntaxAnalyzer, valid_double_parentheses) {
	SyntaxAnalyzer analyzer;

	// ((2 + 3))
	auto tokens = make_tokens({
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 0 },
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 1 },
		Token{ TokenType::NUMBER, "2", 2.0, 2 },
		Token{ TokenType::PLUS, "+", 0.0, 3 },
		Token{ TokenType::NUMBER, "3", 3.0, 4 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 5 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 6 },
	});

	ASSERT_NO_THROW(analyzer.validate(tokens));
}

TEST(SyntaxAnalyzer, rejects_empty_input) {
	SyntaxAnalyzer analyzer;

	auto tokens = make_tokens({});

	EXPECT_THROW(analyzer.validate(tokens), SyntaxError);
}

TEST(SyntaxAnalyzer, rejects_unbalanced_left_paren) {
	SyntaxAnalyzer analyzer;

	// ((1 + 2)
	auto tokens = make_tokens({
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 0 },
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 1 },
		Token{ TokenType::NUMBER, "1", 1.0, 2 },
		Token{ TokenType::PLUS, "+", 0.0, 3 },
		Token{ TokenType::NUMBER, "2", 2.0, 4 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 5 },
	});

	EXPECT_THROW(analyzer.validate(tokens), SyntaxError);
}

TEST(SyntaxAnalyzer, rejects_unbalanced_right_paren) {
	SyntaxAnalyzer analyzer;

	// 1 + 2)
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "1", 1.0, 0 },
		Token{ TokenType::PLUS, "+", 0.0, 1 },
		Token{ TokenType::NUMBER, "2", 2.0, 2 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 3 },
	});

	EXPECT_THROW(analyzer.validate(tokens), SyntaxError);
}

TEST(SyntaxAnalyzer, rejects_consecutive_operators) {
	SyntaxAnalyzer analyzer;

	// 1 + * 2
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "1", 1.0, 0 },
		Token{ TokenType::PLUS, "+", 0.0, 1 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 2 },
		Token{ TokenType::NUMBER, "2", 2.0, 3 },
	});

	EXPECT_THROW(analyzer.validate(tokens), SyntaxError);
}

TEST(SyntaxAnalyzer, rejects_consecutive_operands) {
	SyntaxAnalyzer analyzer;

	// 1 2
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "1", 1.0, 0 },
		Token{ TokenType::NUMBER, "2", 2.0, 1 },
	});

	EXPECT_THROW(analyzer.validate(tokens), SyntaxError);
}

TEST(SyntaxAnalyzer, rejects_trailing_operator) {
	SyntaxAnalyzer analyzer;

	// 1 +
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "1", 1.0, 0 },
		Token{ TokenType::PLUS, "+", 0.0, 1 },
	});

	EXPECT_THROW(analyzer.validate(tokens), SyntaxError);
}

TEST(SyntaxAnalyzer, valid_power_expression) {
	SyntaxAnalyzer analyzer;

	// 2 ^ 3
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::POW, "^", 0.0, 1 },
		Token{ TokenType::NUMBER, "3", 3.0, 2 },
	});

	ASSERT_NO_THROW(analyzer.validate(tokens));
}

TEST(SyntaxAnalyzer, valid_nested_power_expression) {
	SyntaxAnalyzer analyzer;

	// (2 ^ 3) ^ 2
	auto tokens = make_tokens({
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 0 },
		Token{ TokenType::NUMBER, "2", 2.0, 1 },
		Token{ TokenType::POW, "^", 0.0, 2 },
		Token{ TokenType::NUMBER, "3", 3.0, 3 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 4 },
		Token{ TokenType::POW, "^", 0.0, 5 },
		Token{ TokenType::NUMBER, "2", 2.0, 6 },
	});

	ASSERT_NO_THROW(analyzer.validate(tokens));
}
