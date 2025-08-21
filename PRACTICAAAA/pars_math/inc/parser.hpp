#pragma once

#include "ast.hpp"
#include "token.hpp"

#include <string>
#include <vector>

class Parser {
public:
	static ASTNode* parse(const std::vector<Token>&);
private:
	std::vector<Token> tokens;
	std::size_t index = 0;

	Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

	ASTNode* parse();
	ASTNode* parse_sum();
	ASTNode* parse_mul();
	ASTNode* parse_pow();
	ASTNode* parse_unary();
	ASTNode* parse_atom();
	ASTNode* parse_group();
	ASTNode* parse_func();

	Token peek(long = 0) const noexcept;
	void advance() noexcept;
	bool match(TokenType) noexcept;
	void expect(TokenType, const std::string&);
};