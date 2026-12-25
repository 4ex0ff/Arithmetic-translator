#include <gtest/gtest.h>

#include "PostfixConverter.hpp"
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

TEST(PostfixConverter, simple_addition) {
	PostfixConverter converter;

	// 1 + 2
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "1", 1.0, 0 },
		Token{ TokenType::PLUS, "+", 0.0, 1 },
		Token{ TokenType::NUMBER, "2", 2.0, 2 },
	});

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 3);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::PLUS);
}

TEST(PostfixConverter, multiplication_before_addition) {
	PostfixConverter converter;

	// 2 + 3 * 4
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::PLUS, "+", 0.0, 1 },
		Token{ TokenType::NUMBER, "3", 3.0, 2 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 3 },
		Token{ TokenType::NUMBER, "4", 4.0, 4 },
	});

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 5);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[3].type, TokenType::MULTIPLY);
	EXPECT_EQ(rpn[4].type, TokenType::PLUS);
}

TEST(PostfixConverter, left_associativity) {
	PostfixConverter converter;

	// 10 - 3 - 2
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "10", 10.0, 0 },
		Token{ TokenType::MINUS, "-", 0.0, 2 },
		Token{ TokenType::NUMBER, "3", 3.0, 4 },
		Token{ TokenType::MINUS, "-", 0.0, 6 },
		Token{ TokenType::NUMBER, "2", 2.0, 8 },
	});

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 5);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::MINUS);
	EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[4].type, TokenType::MINUS);
}

TEST(PostfixConverter, parentheses_override_precedence) {
	PostfixConverter converter;

	// (2 + 3) * 4
	auto tokens = make_tokens({
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 0 },
		Token{ TokenType::NUMBER, "2", 2.0, 1 },
		Token{ TokenType::PLUS, "+", 0.0, 2 },
		Token{ TokenType::NUMBER, "3", 3.0, 3 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 4 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 5 },
		Token{ TokenType::NUMBER, "4", 4.0, 6 },
	});

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 5);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::PLUS);
	EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

TEST(PostfixConverter, complex_expression) {
	PostfixConverter converter;

	// 23.12 + 3.16 * (8 + 0)
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "23.12", 23.12, 0 },
		Token{ TokenType::PLUS, "+", 0.0, 5 },
		Token{ TokenType::NUMBER, "3.16", 3.16, 7 },
		Token{ TokenType::MULTIPLY, "*", 0.0, 11 },
		Token{ TokenType::LEFT_PAREN, "(", 0.0, 13 },
		Token{ TokenType::NUMBER, "8", 8.0, 14 },
		Token{ TokenType::PLUS, "+", 0.0, 16 },
		Token{ TokenType::NUMBER, "0", 0.0, 18 },
		Token{ TokenType::RIGHT_PAREN, ")", 0.0, 19 },
	});

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 7);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[4].type, TokenType::PLUS);
	EXPECT_EQ(rpn[5].type, TokenType::MULTIPLY);
	EXPECT_EQ(rpn[6].type, TokenType::PLUS);
}

TEST(PostfixConverter, power_simple) {
	PostfixConverter converter;

	// 2 ^ 3
	auto tokens = make_tokens({
		Token{ TokenType::NUMBER, "2", 2.0, 0 },
		Token{ TokenType::POW, "^", 0.0, 1 },
		Token{ TokenType::NUMBER, "3", 3.0, 2 },
	});

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 3);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::POW);
}

TEST(PostfixConverter, power_right_associativity) {
	PostfixConverter converter;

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

	auto rpn = converter.toPostfix(tokens);

	ASSERT_EQ(rpn.size(), 5);
	EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[2].type, TokenType::POW);
	EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
	EXPECT_EQ(rpn[4].type, TokenType::POW);
}
