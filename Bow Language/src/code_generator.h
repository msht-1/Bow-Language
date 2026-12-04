#pragma once
#include "ast.h"
#include <string>
#include <unordered_map>

class CodeGenerator
{
public:
    bool Generate(const Program& program);

    const std::string& GetIR() const;
    const std::string& GetErrorMessage() const;

private:
    bool GenerateStatement(const Statement& statement);
    bool GenerateExpression(const Expression& expression, std::string& result);

    std::string NextTemporary();

    std::unordered_map<std::string, std::string> symbols;
    std::string ir;
    std::string errorMessage;
    unsigned int tempCounter = 0;
};