#pragma once
#include "ast.h"


class ASTPrinter
{
public:
    void Print(const Program&) const;

private:
    void PrintStatement(const Statement&, int) const;
    void PrintExpression(const Expression&, int) const;
};