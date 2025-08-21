#pragma once

#include <string>
#include <vector>
#include <unordered_map>

#include "token.hpp"

struct ASTNode {
	virtual ~ASTNode() = default;
};

struct BinaryNode : ASTNode {
	enum Operator {
		Add, Sub, Mul, Div, Pow
	};

	ASTNode *left, *right;
	Operator op;

	BinaryNode(ASTNode *left, ASTNode *right, TokenType type) : left(left), right(right) {
		static const std::unordered_map<TokenType, Operator> operators = {
			{TokenType::PLUS, Add}, {TokenType::MINUS, Sub},
			{TokenType::STAR, Mul}, {TokenType::SLASH, Div},
			{TokenType::CARET, Pow}
		};

		op = operators.at(type);
	}
};

struct UnaryNode : ASTNode {
	enum Operator {
		Pos, Neg
	};

	ASTNode *base;
	Operator op;

	UnaryNode(ASTNode *base, TokenType type) : base(base), op(type == TokenType::PLUS ? Pos : Neg) {}
};

struct GroupNode : ASTNode {
	ASTNode *base;

	GroupNode(ASTNode* base) : base(base) {}
};

struct FuncNode : ASTNode {
	std::string id;
	std::vector<ASTNode*> args;

	FuncNode(const std::string& id, const std::vector<ASTNode*>& args) : id(id), args(args) {}
};

struct VarNode : ASTNode {
	std::string id;

	VarNode(const std::string& id) : id(id) {}
};

struct NumNode : ASTNode {
	double value;

	NumNode(double value) : value(value) {}
};


