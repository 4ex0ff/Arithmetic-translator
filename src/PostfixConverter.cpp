#include "PostfixConverter.hpp"

Vector<Token> PostfixConverter::toPostfix(const Vector<Token>& infixTokens) {
	Vector<Token> output;
	Stack<Token> ops;

	for (size_t i = 0; i < infixTokens.size(); ++i) {
		Token token = infixTokens[i];
		TokenType type = token.type;

		if (type == TokenType::NUMBER) {
			output.push_back(token);
		}
		else if (isOperator(type)) {
			OperatorInfo currInfo = getOperatorInfo(type);
			while (!ops.empty()) {
				Token topToken = ops.top();
				if (topToken.type == TokenType::LEFT_PAREN) {
					break;
				}
				if (!isOperator(topToken.type)) {
					break;
				}
				OperatorInfo topInfo = getOperatorInfo(topToken.type);
				if (topInfo.priority > currInfo.priority || (topInfo.priority == currInfo.priority && currInfo.associativity == Associativity::LEFT)) {
					output.push_back(ops.top());
					ops.pop();
				}
				else {
					break;
				}
			}
			ops.push(token);
		}
		else if (type == TokenType::LEFT_PAREN) {
			ops.push(token);
		}
		else if (type == TokenType::RIGHT_PAREN) {
			while (!ops.empty() && ops.top().type != TokenType::LEFT_PAREN) {
				output.push_back(ops.top());
				ops.pop();
			}
			ops.pop();
		}
	}

	while (!ops.empty()) {
		output.push_back(ops.top());
		ops.pop();
	}

	return output;
}
