#pragma once
#include <string>
#include <memory>
#include <vector>
#include "token.h"

class Expression
{
public:
	virtual ~Expression() = default;

private:

};

class NumberExpression : public Expression
{
public:

	NumberExpression(const std::string& value);
	
	const std::string& GetValue() const;

private:
	std::string value;
};

class IdentifierExpression : public Expression
{
public:
	IdentifierExpression(const std::string& name);

	const std::string& GetName() const;

private:
	std::string name;
};

class BinaryExpression : public Expression
{
public:
	BinaryExpression(std::unique_ptr<Expression> leftOperand, TokenType op, std::unique_ptr<Expression> rightOperand);
	
	const Expression& GetLeft() const;
	const Expression& GetRight() const;
	
	TokenType GetOperator() const;

private:
	std::unique_ptr<Expression> leftOperand;
	std::unique_ptr<Expression> rightOperand;
	
	TokenType op;
};
class UnaryExpression : public Expression
{
public:
	UnaryExpression(std::unique_ptr<Expression> operand, TokenType op);

	const Expression& GetOperand() const;

	TokenType GetOperator() const;

private:
	TokenType op;
	std::unique_ptr<Expression> operand;
};


class Statement
{
public:
	virtual ~Statement() = default;

private:

};

class VariableDeclaration : public Statement
{
public:
	VariableDeclaration(const std::string& name, std::unique_ptr<Expression> initializer);
	const std::string& GetName() const;
	const Expression& GetInitializer() const;

private:
	std::string name;
	std::unique_ptr<Expression> initializer;
};
class PrintStatement : public Statement
{
public:
	PrintStatement(std::unique_ptr<Expression> expression);

	const Expression& GetExpression() const;

private:
	std::unique_ptr<Expression> expression;
};

class Program
{
public:
	Program(std::vector<std::unique_ptr<Statement>> statements);
	const std::vector<std::unique_ptr<Statement>>& GetStatements() const;

private:
	std::vector<std::unique_ptr<Statement>> statements;
};