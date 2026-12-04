#include <iostream>
#include <string>
#include <filesystem>

#include "compiler_driver.h"
#include "file.h"
#include "lexer.h"
#include "parser.h"
#include "ast_printer.h"
#include "semantic_analyzer.h"
#include "code_generator.h"

int main(int argc, char* argv[]) {

    if (argc != 3) {
        std::cout << "Usage: Bow build <source.bow>\n";
        return 1;
    }

    std::string command = argv[1];

    if (command != "build") {
        std::cout << "Unknown command: " << command << '\n';
        return 1;
    }

    std::filesystem::path sourcePath = argv[2];
    std::filesystem::path irPath = sourcePath;
    irPath.replace_extension(".ll");
    std::filesystem::path outputPath = sourcePath;
    outputPath.replace_extension(".exe");

    file f;

    std::string source = f.ReadFile(sourcePath.string());

    if (source == "Error opening file") {
        std::cout << "Could not open source file: "
            << sourcePath.string() << '\n';
        return 1;
    }

    Lexer lexer(source);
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
    CodeGenerator codeGenerator;

    if (!codeGenerator.Generate(*program)) {
        std::cout << "Code Generation Error: "
            << codeGenerator.GetErrorMessage() << '\n';
        return 1;
    }

    if (!f.WriteFile(irPath.string(), codeGenerator.GetIR())) {
        std::cout << "Error writing LLVM IR file.\n";
        return 1;
    }

    std::cout << "LLVM IR generated successfully!\n";

    CompilerDriver driver;

    if (!driver.Compile(irPath.string(), outputPath.string())) {
        std::cout << "Build Error: "
            << driver.GetErrorMessage() << '\n';
        return 1;
    }

    std::cout << "Build succeeded!\n";
    //ASTPrinter printer;
    //printer.Print(*program);

    return 0;
}
/*std::string TokenTypeToString(TokenType type) {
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
}*/