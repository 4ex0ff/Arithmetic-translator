#include <gtest/gtest.h>

#include "TokenType.hpp"

TEST(TokenType, classify_identifies_numbers) {
	EXPECT_EQ(classify(TokenType::NUMBER), TokenClass::OPERAND);
}

TEST(TokenType, classify_identifies_operators) {
	EXPECT_EQ(classify(TokenType::PLUS), TokenClass::OPERATOR);
	EXPECT_EQ(classify(TokenType::MINUS), TokenClass::OPERATOR);
	EXPECT_EQ(classify(TokenType::MULTIPLY), TokenClass::OPERATOR);
	EXPECT_EQ(classify(TokenType::DIVIDE), TokenClass::OPERATOR);
}

TEST(TokenType, classify_identifies_left_paren) {
	EXPECT_EQ(classify(TokenType::LEFT_PAREN), TokenClass::LEFT_PAREN);
}

TEST(TokenType, classify_identifies_right_paren) {
	EXPECT_EQ(classify(TokenType::RIGHT_PAREN), TokenClass::RIGHT_PAREN);
}

TEST(TokenType, classify_identifies_end) {
	EXPECT_EQ(classify(TokenType::END), TokenClass::END);
}

TEST(TokenType, is_operator_true_for_operators) {
	EXPECT_TRUE(isOperator(TokenType::PLUS));
	EXPECT_TRUE(isOperator(TokenType::MINUS));
	EXPECT_TRUE(isOperator(TokenType::MULTIPLY));
	EXPECT_TRUE(isOperator(TokenType::DIVIDE));
}

TEST(TokenType, is_operator_false_for_non_operators) {
	EXPECT_FALSE(isOperator(TokenType::NUMBER));
	EXPECT_FALSE(isOperator(TokenType::LEFT_PAREN));
	EXPECT_FALSE(isOperator(TokenType::RIGHT_PAREN));
	EXPECT_FALSE(isOperator(TokenType::END));
}

TEST(TokenType, plus_and_minus_have_priority_one) {
	auto plusInfo = getOperatorInfo(TokenType::PLUS);
	EXPECT_EQ(plusInfo.priority, 1);
	EXPECT_EQ(plusInfo.arity, 2);
	EXPECT_EQ(plusInfo.associativity, Associativity::LEFT);

	auto minusInfo = getOperatorInfo(TokenType::MINUS);
	EXPECT_EQ(minusInfo.priority, 1);
	EXPECT_EQ(minusInfo.arity, 2);
	EXPECT_EQ(minusInfo.associativity, Associativity::LEFT);
}

TEST(TokenType, multiply_and_divide_have_priority_two) {
	auto mulInfo = getOperatorInfo(TokenType::MULTIPLY);
	EXPECT_EQ(mulInfo.priority, 2);
	EXPECT_EQ(mulInfo.arity, 2);
	EXPECT_EQ(mulInfo.associativity, Associativity::LEFT);

	auto divInfo = getOperatorInfo(TokenType::DIVIDE);
	EXPECT_EQ(divInfo.priority, 2);
	EXPECT_EQ(divInfo.arity, 2);
	EXPECT_EQ(divInfo.associativity, Associativity::LEFT);
}

TEST(TokenType, pow_has_priority_three_and_right_associativity) {
	auto powInfo = getOperatorInfo(TokenType::POW);
	EXPECT_EQ(powInfo.priority, 3);
	EXPECT_EQ(powInfo.arity, 2);
	EXPECT_EQ(powInfo.associativity, Associativity::RIGHT);
}

TEST(TokenType, is_operator_true_for_pow) {
	EXPECT_TRUE(isOperator(TokenType::POW));
}

TEST(TokenType, classify_pow_is_operator) {
	EXPECT_EQ(classify(TokenType::POW), TokenClass::OPERATOR);
}
