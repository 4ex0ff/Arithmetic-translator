#include <gtest/gtest.h>

#include "LexicalAnalyzer.hpp"
#include "Errors.hpp"

TEST(LexicalAnalyzer, tokenizes_integer) {
	LexicalAnalyzer lexer;
	auto tokens = lexer.tokenize("8");

	ASSERT_EQ(tokens.size(), 1);
	EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
	EXPECT_EQ(tokens[0].lexeme, "8");
	EXPECT_DOUBLE_EQ(tokens[0].numericValue, 8.0);
	EXPECT_EQ(tokens[0].pos, 0);
}

TEST(LexicalAnalyzer, tokenizes_zero) {
	LexicalAnalyzer lexer;
	auto tokens = lexer.tokenize("0");

	ASSERT_EQ(tokens.size(), 1);
	EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
	EXPECT_EQ(tokens[0].lexeme, "0");
	EXPECT_DOUBLE_EQ(tokens[0].numericValue, 0.0);
	EXPECT_EQ(tokens[0].pos, 0);
}

TEST(LexicalAnalyzer, tokenizes_double) {
	LexicalAnalyzer lexer;
	auto tokens = lexer.tokenize("23.12");

	ASSERT_EQ(tokens.size(), 1);
	EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
	EXPECT_EQ(tokens[0].lexeme, "23.12");
	EXPECT_DOUBLE_EQ(tokens[0].numericValue, 23.12);
	EXPECT_EQ(tokens[0].pos, 0);
}

TEST(LexicalAnalyzer, skips_whitespace) {
	LexicalAnalyzer lexer;
	auto tokens = lexer.tokenize("  23.12   +   3  ");

	ASSERT_EQ(tokens.size(), 3);
	EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
	EXPECT_DOUBLE_EQ(tokens[0].numericValue, 23.12);
	EXPECT_EQ(tokens[0].pos, 2);

	EXPECT_EQ(tokens[1].type, TokenType::PLUS);
	EXPECT_EQ(tokens[1].pos, 10);

	EXPECT_EQ(tokens[2].type, TokenType::NUMBER);
	EXPECT_DOUBLE_EQ(tokens[2].numericValue, 3.0);
	EXPECT_EQ(tokens[2].pos, 14);
}

TEST(LexicalAnalyzer, tokenizes_operators_and_parens) {
	LexicalAnalyzer lexer;
	auto tokens = lexer.tokenize("+ - * / ( )");

	ASSERT_EQ(tokens.size(), 6);
	EXPECT_EQ(tokens[0].type, TokenType::PLUS);
	EXPECT_EQ(tokens[0].pos, 0);

	EXPECT_EQ(tokens[1].type, TokenType::MINUS);
	EXPECT_EQ(tokens[1].pos, 2);

	EXPECT_EQ(tokens[2].type, TokenType::MULTIPLY);
	EXPECT_EQ(tokens[2].pos, 4);

	EXPECT_EQ(tokens[3].type, TokenType::DIVIDE);
	EXPECT_EQ(tokens[3].pos, 6);

	EXPECT_EQ(tokens[4].type, TokenType::LEFT_PAREN);
	EXPECT_EQ(tokens[4].pos, 8);

	EXPECT_EQ(tokens[5].type, TokenType::RIGHT_PAREN);
	EXPECT_EQ(tokens[5].pos, 10);
}

TEST(LexicalAnalyzer, rejects_invalid_characters) {
	LexicalAnalyzer lexer;
	EXPECT_THROW(lexer.tokenize("2 @ 3"), LexicalError);
}

TEST(LexicalAnalyzer, rejects_multiple_dots) {
	LexicalAnalyzer lexer;
	EXPECT_THROW(lexer.tokenize("12.3.4"), LexicalError);
}

TEST(LexicalAnalyzer, rejects_standalone_dot) {
	LexicalAnalyzer lexer;
	EXPECT_THROW(lexer.tokenize("."), LexicalError);
}

TEST(LexicalAnalyzer, rejects_trailing_dot) {
	LexicalAnalyzer lexer;
	EXPECT_THROW(lexer.tokenize("5."), LexicalError);
}

TEST(LexicalAnalyzer, tokenizes_power_operator) {
	LexicalAnalyzer lexer;
	auto tokens = lexer.tokenize("2 ^ 3");

	ASSERT_EQ(tokens.size(), 3);
	EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
	EXPECT_EQ(tokens[0].pos, 0);

	EXPECT_EQ(tokens[1].type, TokenType::POW);
	EXPECT_EQ(tokens[1].pos, 2);

	EXPECT_EQ(tokens[2].type, TokenType::NUMBER);
	EXPECT_EQ(tokens[2].pos, 4);
}
