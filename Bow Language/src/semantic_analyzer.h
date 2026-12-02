#pragma once
#include "ast.h"
#include <string>
#include <unordered_set>

class SemanticAnalyzer
{
public:
    bool Analyze(const Program& program);
    const std::string& GetErrorMessage() const;

private:
    bool AnalyzeStatement(const Statement& statement);
    bool AnalyzeExpression(const Expression& expression);

    std::unordered_set<std::string> symbols;
    std::string errorMessage;

};