#include "parser.hpp"

#include <string>
#include <vector>
#include <stdexcept>

ASTNode* Parser::parse(const std::vector<Token>& tokens) {
	Parser parser(tokens);
	return parser.parse();
}

ASTNode* Parser::parse() {
	return parse_sum();
}

ASTNode* Parser::parse_sum() {
	auto lhs = parse_mul();
	while (match(TokenType::PLUS) ||  match(TokenType::MINUS)) {
		auto op = peek(-1).type;
		auto rhs = parse_mul();
		lhs = new BinaryNode(lhs, rhs, op);
	}
	return lhs;
}

ASTNode* Parser::parse_mul() {
	auto lhs = parse_pow();
	while (match(TokenType::STAR) ||  match(TokenType::SLASH)) {
		auto op = peek(-1).type;
		auto rhs = parse_pow();
		lhs = new BinaryNode(lhs, rhs, op);
	}
	return lhs;
}

ASTNode* Parser::parse_pow() {
	auto lhs = parse_unary();
	if (match(TokenType::CARET)) {
		auto rhs = parse_pow();
		lhs = new BinaryNode(lhs, rhs, TokenType::CARET);
	}
	return lhs;
}

ASTNode* Parser::parse_unary() {
	if (match(TokenType::PLUS) ||  match(TokenType::MINUS)) {
		auto op = peek(-1).type;
		auto base = parse_unary();
		return new UnaryNode(base, op);
	}
	return parse_atom();
}

ASTNode* Parser::parse_atom() {
	if (match(TokenType::NUM)) {
		return new NumNode(std::stod(peek(-1).value));
	}

	if (match(TokenType::LPAREN)) {
		return parse_group();
	}

	if (match(TokenType::ID)) {
		if (match(TokenType::LPAREN)) {
			return parse_func();
		}
		return new VarNode(peek(-1).value);
	}

	throw std::runtime_error("Unexpected token " + peek().value);
}

ASTNode* Parser::parse_group() {
	auto base = parse();
	expect(TokenType::RPAREN, "Expected ), got " + peek().value);
	return new GroupNode(base);
}

ASTNode* Parser::parse_func() {
	auto id = peek(-2).value;
	std::vector<ASTNode*> args;
	if (!match(TokenType::RPAREN)) {
		do {
			args.push_back(parse());
		} while(match(TokenType::COMMA));
		expect(TokenType::RPAREN, "Unclosed function parameter list");
	}

	return new FuncNode(id, args);
}

Token Parser::peek(long offset) const noexcept {
	return static_cast<std::size_t>(index + offset) < tokens.size() ? tokens[index + offset] : Token{TokenType::END};
}

void Parser::advance() noexcept {
	++index;
}

bool Parser::match(TokenType type) noexcept {
	if (peek() == type) {
		advance();
		return true;
	}
	return false;
}

void Parser::expect(TokenType type, const std::string& message) {
	if (!match(type)) {
		throw std::runtime_error(message);
	}
}