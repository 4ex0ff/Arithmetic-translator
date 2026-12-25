#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>
#include <cstddef>

#include "TokenType.hpp"

struct Token {
	TokenType type = TokenType::END;
	std::string lexeme;
	double numericValue = 0.0;
	size_t pos = std::string::npos;
};

#endif
