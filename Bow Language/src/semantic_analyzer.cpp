#include "semantic_analyzer.h"

bool SemanticAnalyzer::Analyze(const Program& program) {
    symbols.clear();
    errorMessage.clear();

    for (const auto& statement : program.GetStatements()) {
        if (!AnalyzeStatement(*statement)) {
            return false;
        }
    }
    return true;
}
bool SemanticAnalyzer::AnalyzeStatement(const Statement& statement) {
    if (const auto* declaration = dynamic_cast<const VariableDeclaration*>(&statement)) {
        const std::string& name = declaration->GetName();
        
        if (symbols.find(name) != symbols.end()) {
            errorMessage = "Variable '" + name + "' is already declared.";
            return false;
        }

        if (!AnalyzeExpression(declaration->GetInitializer())) {
            return false;
        }

        symbols.insert(name);
        return true;
    }
    else if (const auto* print = dynamic_cast<const PrintStatement*>(&statement)) {
        return AnalyzeExpression(print->GetExpression());
    }

    errorMessage = "Unknown statement type.";
    return false;
}
bool SemanticAnalyzer::AnalyzeExpression(const Expression& expression) {
    if (dynamic_cast<const NumberExpression*>(&expression)) {
        return true;
    }
    else if (const auto* identifier = dynamic_cast<const IdentifierExpression*>(&expression)) {
        const std::string& name = identifier->GetName();

        if (symbols.find(name) == symbols.end()) {
            errorMessage = "Undefined variable '" + name + "'.";
            return false;
        }

        return true;
    }
    else if (const auto* binary = dynamic_cast<const BinaryExpression*>(&expression)) {
        if (!AnalyzeExpression(binary->GetLeft())) {
            return false;
        }

        if (!AnalyzeExpression(binary->GetRight())) {
            return false;
        }

        return true;
    }
    else if (const auto* unary = dynamic_cast<const UnaryExpression*>(&expression)) {
        return AnalyzeExpression(unary->GetOperand());
    }

    errorMessage = "Unknown expression type.";
    return false;
}
const std::string& SemanticAnalyzer::GetErrorMessage() const {
    return errorMessage;
}