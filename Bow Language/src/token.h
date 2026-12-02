#pragma once
#include <string>

enum class TokenType {
    Let,
    Identifier,
    Print,
    Number,
    Equal,
    EqualEqual,
    Colon,
    Semicolon,
    Plus,
    Minus,
    Asterisk,
    Comma,
    Sharp,
    Ampersand,
    At,
    Slash,
    Exclamation,
    DoubleQuotes,
    SingleQuotes,
    LeftParen,
    RightParen,
    EndOfFile,
    Unknown
};

struct Token {
    TokenType type;
    std::string value;
};