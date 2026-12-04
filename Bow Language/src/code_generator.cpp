#include "code_generator.h"

std::string CodeGenerator::NextTemporary() {
    return "%t" + std::to_string(tempCounter++);
}

bool CodeGenerator::Generate(const Program& program) {
    symbols.clear();
    ir.clear();
    errorMessage.clear();
    tempCounter = 0;

    ir += "@.fmt = private unnamed_addr constant [6 x i8] c\"%lld\\0A\\00\", align 1\n";
    ir += "declare i32 @printf(ptr, ...)\n\n";

    ir += "define i32 @main() {\n";
    ir += "entry:\n";

    for (const auto& statement : program.GetStatements()) {
        if (!GenerateStatement(*statement)) {
            ir.clear();
            return false;
        }
    }

    ir += "  ret i32 0\n";
    ir += "}\n";

    return true;
}

bool CodeGenerator::GenerateStatement(const Statement& statement) {
    if (const auto* declaration = dynamic_cast<const VariableDeclaration*>(&statement)) {
        const std::string& name = declaration->GetName();

        if (symbols.find(name) != symbols.end()) {
            errorMessage = "Variable '" + name + "' is already declared.";
            return false;
        }

        std::string value;

        if (!GenerateExpression(declaration->GetInitializer(), value)) {
            return false;
        }

        symbols.emplace(name, value);
        return true;
    }
    else if (const auto* print = dynamic_cast<const PrintStatement*>(&statement)) {
        std::string value;

        if (!GenerateExpression(print->GetExpression(), value)) {
            return false;
        }

        std::string temporary = NextTemporary();

        ir += "  " + temporary +
            " = call i32 (ptr, ...) @printf(ptr @.fmt, i64 " +
            value + ")\n";

        return true;
    }

    errorMessage = "Unknown statement type.";
    return false;
}

bool CodeGenerator::GenerateExpression(const Expression& expression, std::string& result) {
    if (const auto* number = dynamic_cast<const NumberExpression*>(&expression)) {
        result = number->GetValue();
        return true;
    }
    else if (const auto* identifier = dynamic_cast<const IdentifierExpression*>(&expression)) {
        const std::string& name = identifier->GetName();

        auto symbol = symbols.find(name);

        if (symbol == symbols.end()) {
            errorMessage = "Undefined variable '" + name + "'.";
            return false;
        }

        result = symbol->second;
        return true;
    }
    else if (const auto* binary = dynamic_cast<const BinaryExpression*>(&expression)) {
        std::string left;
        std::string right;

        if (!GenerateExpression(binary->GetLeft(), left)) {
            return false;
        }

        if (!GenerateExpression(binary->GetRight(), right)) {
            return false;
        }

        std::string operation;

        switch (binary->GetOperator()) {
        case TokenType::Plus:
            operation = "add";
            break;

        case TokenType::Minus:
            operation = "sub";
            break;

        case TokenType::Asterisk:
            operation = "mul";
            break;

        case TokenType::Slash:
            operation = "sdiv";
            break;

        default:
            errorMessage = "Unsupported binary operator.";
            return false;
        }

        result = NextTemporary();

        ir += "  " + result + " = " + operation +
            " i64 " + left + ", " + right + "\n";

        return true;
    }
    else if (const auto* unary = dynamic_cast<const UnaryExpression*>(&expression)) {
        std::string operand;

        if (!GenerateExpression(unary->GetOperand(), operand)) {
            return false;
        }

        if (unary->GetOperator() != TokenType::Minus) {
            errorMessage = "Unsupported unary operator.";
            return false;
        }

        result = NextTemporary();

        ir += "  " + result + " = sub i64 0, " + operand + "\n";

        return true;
    }

    errorMessage = "Unknown expression type.";
    return false;
}

const std::string& CodeGenerator::GetIR() const {
    return ir;
}

const std::string& CodeGenerator::GetErrorMessage() const {
    return errorMessage;
}