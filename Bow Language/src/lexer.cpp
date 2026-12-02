#include "lexer.h"
#include <cctype>
#include <string>

char Lexer::CurrentChar() const {
	if (position >= text.size()) {
		return '\0';
	}
	else {
		return text[position];
	}
}
void Lexer::Advance() {
	if (position < text.size()) {
		position++;
	}
}
Token Lexer::NextToken() {
	std::string identifier;
	std::string number;
	std::string unknownIdentifier;

	while (std::isspace(static_cast<unsigned char>(CurrentChar()))) {
		Advance();
	}
	if (CurrentChar() == '\0') {
		return { TokenType::EndOfFile, "" };
	}

	if (std::isdigit(static_cast<unsigned char>(CurrentChar()))) {
		while (std::isdigit(static_cast<unsigned char>(CurrentChar()))) {
			number += CurrentChar();
			Advance();
		}
		return { TokenType::Number, number };
	}
	else if (std::isalpha(static_cast<unsigned char>(CurrentChar())) || CurrentChar() == '_') {
		while (std::isalnum(static_cast<unsigned char>(CurrentChar())) || CurrentChar() == '_') {
			identifier += CurrentChar();
			Advance();
		}
		if (identifier == "let") {
			return { TokenType::Let, identifier };
		}
		else if (identifier == "print") {
			return { TokenType::Print, identifier };
		}
		else {
			return { TokenType::Identifier, identifier };
		}
	}
	else if (std::ispunct(static_cast<unsigned char>(CurrentChar()))) {
		switch (CurrentChar()) {
		case ';':
			Advance();
			return { TokenType::Semicolon, ";"};
		case '=':
			Advance();
			if (CurrentChar() == '=') {
				Advance();
				return { TokenType::EqualEqual, "==" };
			}
			return { TokenType::Equal, "=" };
		case ':':
			Advance();
			return { TokenType::Colon, ":"};
		case '!':
			Advance();
			return { TokenType::Exclamation, "!"};
		case '/':
			Advance();
			return { TokenType::Slash, "/"};
		case '+':
			Advance();
			return { TokenType::Plus, "+"};
		case '-':
			Advance();
			return { TokenType::Minus, "-"};
		case '*':
			Advance();
			return { TokenType::Asterisk, "*"};
		case ',':
			Advance();
			return { TokenType::Comma, ","};
		case '@':
			Advance();
			return { TokenType::At, "@"};
		case '&':
			Advance();
			return { TokenType::Ampersand, "&"};
		case '#':
			Advance();
			return { TokenType::Sharp, "#"};
		case '(':
			Advance();
			return { TokenType::LeftParen, "(" };
		case ')':
			Advance();
			return { TokenType::RightParen, ")" };
		default:
			unknownIdentifier = CurrentChar();
			Advance();
			return { TokenType::Unknown, unknownIdentifier };
		}
	}
	else {
		unknownIdentifier = CurrentChar();
		Advance();
		return { TokenType::Unknown, unknownIdentifier };
	}
}