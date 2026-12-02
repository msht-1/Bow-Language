#include "iostream"
#include "ast_printer.h"

void ASTPrinter::Print(const Program& program) const {
    std::cout << "Program\n";

    for (const auto& statement : program.GetStatements()) {
    PrintStatement(*statement, 1);
}
}
void ASTPrinter::PrintExpression(const Expression& expression, int indentLevel) const {
    for (int i = 0; i < indentLevel; i++) {
        std::cout << "  ";
    }

    if (const auto* number = dynamic_cast<const NumberExpression*>(&expression)) {
        std::cout << "NumberExpression: " << number->GetValue() << '\n';
    }
    else if (const auto* identifier = dynamic_cast<const IdentifierExpression*>(&expression)) {
        std::cout << "IdentifierExpression: " << identifier->GetName() << '\n';
    }
    else if (const auto* binary = dynamic_cast<const BinaryExpression*>(&expression))
    {
        std::cout << "BinaryExpression: ";

        TokenType binaryOp = binary->GetOperator();
        if (binaryOp == TokenType::Asterisk)
        {
            std::cout << "Asterisk"<< '\n';
        }        
        else if (binaryOp == TokenType::Slash)
        {
            std::cout << "Slash" << '\n';
        }
        else if (binaryOp == TokenType::Plus) {
            std::cout << "Plus" << '\n';
        }
        else if (binaryOp == TokenType::Minus) {
            std::cout << "Minus" << '\n';
        }
        PrintExpression(binary->GetLeft(), indentLevel + 1);
        PrintExpression(binary->GetRight(), indentLevel + 1);
    }
    else if (const auto* unary = dynamic_cast<const UnaryExpression*>(&expression))
    {
        std::cout << "UnaryExpression: ";

        TokenType unaryOp = unary->GetOperator();
        if (unaryOp == TokenType::Minus) {
            std::cout << "Minus" << '\n';
        }
        PrintExpression(unary->GetOperand(), indentLevel + 1);
    }
}
void ASTPrinter::PrintStatement(const Statement& statement, int indentLevel) const {


    if (const auto* declaration = dynamic_cast<const VariableDeclaration*>(&statement)) {
        for (int i = 0; i < indentLevel; i++) {
            std::cout << "  ";
        }
        std::cout << "VariableDeclaration\n";

        for (int i = 0; i < indentLevel + 1; i++) {
            std::cout << "  ";
        }
        std::cout << "Name: " << declaration->GetName() << '\n';

        for (int i = 0; i < indentLevel + 1; i++) {
            std::cout << "  ";
        }
        std::cout << "Initializer:\n";

        PrintExpression(declaration->GetInitializer(), indentLevel + 2);
    }
    else if (const auto* print = dynamic_cast<const ::PrintStatement*>(&statement))
    {
        for (int i = 0; i < indentLevel; i++) {
            std::cout << "  ";
        }
        std::cout << "PrintStatement\n";

        for (int i = 0; i < indentLevel + 1; i++) {
            std::cout << "  ";
        }
        std::cout << "Expression:\n";

        PrintExpression(print->GetExpression(), indentLevel + 2);
    }
}