#pragma once
#include <cstddef>
#include <string>
#include "token.h"

class Lexer {
public:
	Lexer(const std::string& source) : text(source) {}
	Token NextToken();
	char CurrentChar() const;
	void Advance();
private:
	std::string text;
	std::size_t position = 0;
};
