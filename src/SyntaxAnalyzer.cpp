#include "SyntaxAnalyzer.hpp"

namespace {

	enum class State {
		START,
		AFTER_OPERAND,
		AFTER_OPERATOR,
		AFTER_LEFT_PAREN,
		AFTER_RIGHT_PAREN
	};

}

void SyntaxAnalyzer::validate(const Vector<Token>& tokens) {
	if (tokens.size() == 0) {
		throw SyntaxError("Пустой поток токенов");
	}

	State state = State::START;
	int parenDepth = 0;

	for (size_t i = 0; i < tokens.size(); ++i) {
		const Token token = tokens[i];
		const TokenClass tClass = classify(token.type);

		switch (state) {
		case State::START: {
			switch (tClass) {
			case TokenClass::OPERAND:
				state = State::AFTER_OPERAND;
				break;
			case TokenClass::LEFT_PAREN:
				++parenDepth;
				state = State::AFTER_LEFT_PAREN;
				break;
			default:
				throw SyntaxError("Ожидался операнд или '(' в позиции " + std::to_string(token.pos));
			}
			break;
		}
		case State::AFTER_OPERAND: {
			switch (tClass) {
			case TokenClass::OPERATOR:
				state = State::AFTER_OPERATOR;
				break;
			case TokenClass::RIGHT_PAREN:
				--parenDepth;
				if (parenDepth < 0) {
					throw SyntaxError("Несбалансированная скобка ')' в позиции " + std::to_string(token.pos));
				}
				state = State::AFTER_RIGHT_PAREN;
				break;
			default:
				throw SyntaxError("Ожидался оператор, ')' или конец выражения в позиции " + std::to_string(token.pos));
			}
			break;
		}
		case State::AFTER_OPERATOR: {
			switch (tClass) {
			case TokenClass::OPERAND:
				state = State::AFTER_OPERAND;
				break;
			case TokenClass::LEFT_PAREN:
				++parenDepth;
				state = State::AFTER_LEFT_PAREN;
				break;
			default:
				throw SyntaxError("Ожидался операнд или '(' в позиции " + std::to_string(token.pos));
			}
			break;
		}
		case State::AFTER_LEFT_PAREN: {
			switch (tClass) {
			case TokenClass::OPERAND:
				state = State::AFTER_OPERAND;
				break;
			case TokenClass::LEFT_PAREN:
				++parenDepth;
				state = State::AFTER_LEFT_PAREN;
				break;
			default:
				throw SyntaxError("Ожидался операнд или '(' в позиции " + std::to_string(token.pos));
			}
			break;
		}
		case State::AFTER_RIGHT_PAREN: {
			switch (tClass) {
			case TokenClass::OPERATOR:
				state = State::AFTER_OPERATOR;
				break;
			case TokenClass::RIGHT_PAREN:
				--parenDepth;
				if (parenDepth < 0) {
					throw SyntaxError("Несбалансированная скобка ')' в позиции " + std::to_string(token.pos));
				}
				state = State::AFTER_RIGHT_PAREN;
				break;
			default:
				throw SyntaxError("Ожидался оператор, ')' или конец выражения в позиции " + std::to_string(token.pos));
			}
			break;
		}
		}
	}

	if (parenDepth != 0) {
		throw SyntaxError("Несбалансированные скобки");
	}

	if (state == State::AFTER_OPERATOR) {
		throw SyntaxError("Неожиданный конец выражения");
	}
}
