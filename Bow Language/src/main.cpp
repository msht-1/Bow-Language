#include <iostream>
#include <string>

#include "file.h"
#include "lexer.h"
#include "parser.h"
#include "ast_printer.h"
#include "semantic_analyzer.h"

int main() {
    file f;

    std::string filePath = "src/test.txt";

    Lexer lexer(f.ReadFile(filePath));
    Parser parser(lexer);

    auto program = parser.ParseProgram();

    if (!program) {
        std::cout << "Syntax Error!\n";
        return 1;
    }
    SemanticAnalyzer semanticAnalyzer;

    if (!semanticAnalyzer.Analyze(*program)) {
        std::cout << "Semantic Error: "
            << semanticAnalyzer.GetErrorMessage() << '\n';
        return 1;
    }

    ASTPrinter printer;
    printer.Print(*program);

    return 0;
}
std::string TokenTypeToString(TokenType type) {
    switch (type) {
    case TokenType::Let:         return "Let";
    case TokenType::Identifier:  return "Identifier";
    case TokenType::Number:      return "Number";
    case TokenType::Equal:       return "Equal";
    case TokenType::EqualEqual:  return "EqualEqual";
    case TokenType::Colon:       return "Colon";
    case TokenType::Semicolon:   return "Semicolon";
    case TokenType::Plus:        return "Plus";
    case TokenType::Minus:       return "Minus";
    case TokenType::Asterisk:    return "Asterisk";
    case TokenType::Comma:       return "Comma";
    case TokenType::Sharp:       return "Sharp";
    case TokenType::Ampersand:   return "Ampersand";
    case TokenType::At:          return "At";
    case TokenType::Exclamation: return "Exclamation";
    case TokenType::Slash:       return "Slash";
    case TokenType::EndOfFile:   return "EndOfFile";
    case TokenType::Unknown:     return "Unknown";
    default:                     return "Unknown";
    }
}