#include "ast.h"
#include <utility>

NumberExpression::NumberExpression(const std::string& value) : value(value) {}

const std::string& NumberExpression::GetValue() const {
	return value;
}

IdentifierExpression::IdentifierExpression(const std::string& name) : name(name) {}

const std::string& IdentifierExpression::GetName() const {
	return name;
}

BinaryExpression::BinaryExpression
	(std::unique_ptr<Expression> leftOperand, TokenType op, std::unique_ptr<Expression> rightOperand) : 
	leftOperand(std::move(leftOperand)), rightOperand(std::move(rightOperand)), op(op) {}

const Expression& BinaryExpression::GetLeft() const {
	return *leftOperand;
}
const Expression& BinaryExpression::GetRight() const {
	return *rightOperand;
}
TokenType BinaryExpression::GetOperator() const {
	return op;
}

UnaryExpression::UnaryExpression(std::unique_ptr<Expression> operand, TokenType op) : operand(std::move(operand)), op(op) {}

const Expression& UnaryExpression::GetOperand() const {
	return *operand;
}
TokenType UnaryExpression::GetOperator() const {
	return op;
}

PrintStatement::PrintStatement(std::unique_ptr<Expression> expression) : expression(std::move(expression)){}
const Expression& PrintStatement::GetExpression() const{
	return *expression;
}

VariableDeclaration::VariableDeclaration(const std::string& name, std::unique_ptr<Expression> initializer) : name(name), initializer(std::move(initializer)) {}

const std::string& VariableDeclaration::GetName() const {
	return name;
}
const Expression& VariableDeclaration::GetInitializer() const {
	return *initializer;
}

Program::Program(std::vector<std::unique_ptr<Statement>> statements) : statements(std::move(statements)) {}

const std::vector<std::unique_ptr<Statement>>& Program::GetStatements() const {
	return statements;
}