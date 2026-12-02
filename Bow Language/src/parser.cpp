#include "parser.h"
#include <utility>
#include <vector>
#include <memory>
#include <string>

Parser::Parser(Lexer& lexer) : lexer(lexer), currentToken(lexer.NextToken()) {}

void Parser::Advance() {
	currentToken = lexer.NextToken();
}
bool Parser::Expect(TokenType expectedTokenType) {
	if (currentToken.type == expectedTokenType) {
		Parser::Advance();
		return true;
	}
	else {
		return false;
	}
}
std::unique_ptr<VariableDeclaration> Parser::ParseVariableDeclaration() {
	if (!Expect(TokenType::Let)) {
		return nullptr;
	}

	std::string name = currentToken.value;

	if (!Expect(TokenType::Identifier)) {
		return nullptr;
	}

	if (!Expect(TokenType::Equal)) {
		return nullptr;
	}

	std::unique_ptr<Expression> initializer = ParseExpression();

	if (!initializer) {
		return nullptr;
	}

	if (!Expect(TokenType::Semicolon)) {
		return nullptr;
	}

	return std::make_unique<VariableDeclaration>(
		name,
		std::move(initializer)
	);
}
std::unique_ptr<Program> Parser::ParseProgram() {
	std::vector<std::unique_ptr<Statement>> statements;

	while (currentToken.type != TokenType::EndOfFile) {
		std::unique_ptr<Statement> statement;

		if (currentToken.type == TokenType::Let) {
			statement = ParseVariableDeclaration();
		}
		else if (currentToken.type == TokenType::Print) {
			statement = ParsePrintStatement();
		}
		else {
			return nullptr;
		}

		if (!statement) {
			return nullptr;
		}

		statements.push_back(std::move(statement));
	}
	return std::make_unique<Program>(std::move(statements));
}
std::unique_ptr<Expression> Parser::ParseExpression() {
    return ParseTerm();
}
std::unique_ptr<Expression> Parser::ParsePrimaryExpression() {
	if (currentToken.type == TokenType::Number) {
		std::string oldValue = currentToken.value;
		Advance();
		return std::make_unique<NumberExpression>(oldValue);
	}
	else if (currentToken.type == TokenType::Identifier) {
		std::string oldValue = currentToken.value;
		Advance();
		return std::make_unique<IdentifierExpression>(oldValue);
	}
	else if (currentToken.type == TokenType::LeftParen) {
		Advance();
		std::unique_ptr<Expression> expression = ParseExpression();
		if (!expression) { return nullptr; }
		if (currentToken.type != TokenType::RightParen) { return nullptr; }
		Advance();
		return expression;
	}
	else {
		return nullptr;
	}
}
std::unique_ptr<Expression> Parser::ParseFactor() {
	std::unique_ptr<Expression> leftSide = ParseUnaryExpression();
	if (!leftSide ) {
		return nullptr;
	}
	while (currentToken.type == TokenType::Asterisk || currentToken.type == TokenType::Slash)
	{
		TokenType currentTokenType = currentToken.type;
		Advance();
		std::unique_ptr<Expression> rightSide = ParseUnaryExpression();
		if (!rightSide) { return nullptr; }
		leftSide = std::make_unique<BinaryExpression>(std::move(leftSide), currentTokenType, std::move(rightSide));
	}
	return leftSide;
}
std::unique_ptr<Expression> Parser::ParseTerm() {
	std::unique_ptr<Expression> leftSide = ParseFactor();
	if (!leftSide) {
		return nullptr;
	}
	while (currentToken.type == TokenType::Plus || currentToken.type == TokenType::Minus)
	{
		TokenType currentTokenType = currentToken.type;
		Advance();
		std::unique_ptr<Expression> rightSide = ParseFactor();
		if (!rightSide) { return nullptr; }
		leftSide = std::make_unique<BinaryExpression>(std::move(leftSide), currentTokenType, std::move(rightSide));
	}
	return leftSide;
}
std::unique_ptr<Expression> Parser::ParseUnaryExpression() {
	if (currentToken.type == TokenType::Minus) {
		TokenType op = currentToken.type;
		Advance();

		std::unique_ptr<Expression> operand = ParseUnaryExpression();
		if (!operand) return nullptr;

		return std::make_unique<UnaryExpression>(
			std::move(operand),
			op
		);
	}

	return ParsePrimaryExpression();
}
std::unique_ptr<PrintStatement> Parser::ParsePrintStatement() {
	if (!Expect(TokenType::Print)) return nullptr;
	if (!Expect(TokenType::LeftParen)) return nullptr;

	std::unique_ptr<Expression> expression = ParseExpression();
	if (!expression) return nullptr;

	if (!Expect(TokenType::RightParen)) return nullptr;
	if (!Expect(TokenType::Semicolon)) return nullptr;

	return std::make_unique<PrintStatement>(std::move(expression));
}