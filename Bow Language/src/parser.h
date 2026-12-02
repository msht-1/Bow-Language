#pragma once
#include "lexer.h"
#include "ast.h"
#include <memory>
class Parser
{
public:
	Parser(Lexer& lexer);
	void Advance();
	std::unique_ptr<Program> ParseProgram();

private:
	Lexer& lexer;
	Token currentToken;
	
	bool Expect(TokenType);
	std::unique_ptr<VariableDeclaration> ParseVariableDeclaration();
	std::unique_ptr<Expression> ParseExpression();
	std::unique_ptr<Expression> ParsePrimaryExpression();
	std::unique_ptr<Expression> ParseFactor();
	std::unique_ptr<Expression> ParseTerm();
	std::unique_ptr<Expression> ParseUnaryExpression();
	std::unique_ptr<PrintStatement> ParsePrintStatement();
};
