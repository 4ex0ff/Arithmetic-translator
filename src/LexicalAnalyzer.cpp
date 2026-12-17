#include "LexicalAnalyzer.hpp"

#include <stdexcept>
#include <string>

namespace {

// Состояния конечного автомата
enum class State {
	START,
	IN_INT,
	DOT,
	IN_FRAC,
};

// Классы символов
enum class SymbolClass {
	DIGIT,
	DOT,
	OPERATOR,
	LPAREN,
	RPAREN,
	SPACE,
	END,
	INVALID,
};

// Классификация одного символа по группам
SymbolClass classifyChar(char ch) {
	switch (ch) {
	case '0': case '1': case '2': case '3': case '4':
	case '5': case '6': case '7': case '8': case '9':
		return SymbolClass::DIGIT;
	case '.':
		return SymbolClass::DOT;
	case '+': case '-': case '*': case '/': case '^':
		return SymbolClass::OPERATOR;
	case '(':
		return SymbolClass::LPAREN;
	case ')':
		return SymbolClass::RPAREN;
	case ' ': case '\t': case '\n': case '\r':
		return SymbolClass::SPACE;
	case '\0':
		return SymbolClass::END;
	default:
		return SymbolClass::INVALID;
	}
}

// Сохранить накопленное число как токен NUMBER
void saveNumber(Vector<Token>& tokens, std::string& lexeme, size_t startPos) {
	double value = std::stod(lexeme);
	tokens.push_back(Token{ TokenType::NUMBER, lexeme, value, startPos });
	lexeme.clear();
}

}

Vector<Token> LexicalAnalyzer::tokenize(const std::string& expression) {
	Vector<Token> tokens;
	State state = State::START;
	size_t startPos = 0;
	std::string lexeme;

	size_t i = 0;
	const size_t len = expression.length();

	while (i <= len) {
		const char ch = (i < len) ? expression[i] : '\0';
		const SymbolClass sClass = classifyChar(ch);

		switch (state) {
		case State::START: {
			switch (sClass) {
			case SymbolClass::DIGIT:
				state = State::IN_INT;
				startPos = i;
				lexeme = ch;
				++i;
				break;
			case SymbolClass::DOT:
				state = State::DOT;
				startPos = i;
				lexeme = ch;
				++i;
				break;
			case SymbolClass::OPERATOR: {
				TokenType type = TokenType::END;
				switch (ch) {
				case '+': type = TokenType::PLUS; break;
				case '-': type = TokenType::MINUS; break;
				case '*': type = TokenType::MULTIPLY; break;
				case '/': type = TokenType::DIVIDE; break;
				case '^': type = TokenType::POW; break;
				}
				tokens.push_back(Token{ type, std::string(1, ch), 0.0, i });
				++i;
				break;
			}
			case SymbolClass::LPAREN:
				tokens.push_back(Token{ TokenType::LEFT_PAREN, "(", 0.0, i });
				++i;
				break;
			case SymbolClass::RPAREN:
				tokens.push_back(Token{ TokenType::RIGHT_PAREN, ")", 0.0, i });
				++i;
				break;
			case SymbolClass::SPACE:
				++i;
				break;
			case SymbolClass::END:
				return tokens;
			case SymbolClass::INVALID:
				throw LexicalError("Unknown character '" + std::string(1, ch) + "' at position " + std::to_string(i));
			}
			break;
		}
		case State::IN_INT: {
			switch (sClass) {
			case SymbolClass::DIGIT:
				lexeme += ch;
				++i;
				break;
			case SymbolClass::DOT:
				lexeme += ch;
				state = State::DOT;
				++i;
				break;
			case SymbolClass::OPERATOR:
			case SymbolClass::LPAREN:
			case SymbolClass::RPAREN:
			case SymbolClass::SPACE:
			case SymbolClass::END:
				saveNumber(tokens, lexeme, startPos);
				state = State::START;
				// не продвигаем i: символ будет обработан в START на следующем шаге
				break;
			case SymbolClass::INVALID:
				throw LexicalError("Invalid character '" + std::string(1, ch) + "' after digit at position " + std::to_string(i));
			}
			break;
		}
		case State::DOT: {
			switch (sClass) {
			case SymbolClass::DIGIT:
				lexeme += ch;
				state = State::IN_FRAC;
				++i;
				break;
			default:
				// точка без дробных цифр, вторая точка или конец после точки
				throw LexicalError("Expected digit after decimal separator, position " + std::to_string(startPos));
			}
			break;
		}
		case State::IN_FRAC: {
			switch (sClass) {
			case SymbolClass::DIGIT:
				lexeme += ch;
				++i;
				break;
			case SymbolClass::OPERATOR:
			case SymbolClass::LPAREN:
			case SymbolClass::RPAREN:
			case SymbolClass::SPACE:
			case SymbolClass::END:
				saveNumber(tokens, lexeme, startPos);
				state = State::START;
				break;
			case SymbolClass::DOT:
				throw LexicalError("Second decimal separator in number, position " + std::to_string(i));
			case SymbolClass::INVALID:
				throw LexicalError("Invalid character '" + std::string(1, ch) + "' in fractional part of number, position " + std::to_string(i));
			}
			break;
		}
		}
	}

	return tokens;
}
