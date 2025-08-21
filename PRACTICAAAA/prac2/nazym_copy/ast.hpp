#pragma once

#include <string>
#include <vector>

struct ASTNode {
	virtual ~ASTNode() = default;
};

struct BinaryNode : ASTNode {
	enum Operator {
		Add, Sub, Mul, Div, Pow
	};

	ASTNode *left, *right;
	Operator op;

	BinaryNode(ASTNode *left, ASTNode *right, Operator op) : left(left), right(right), op(op) {}
};

struct UnaryNode : ASTNode {
	enum Operator {
		Pos, Neg
	};

	ASTNode *base;
	Operator op;

	UnaryNode(ASTNode *base, Operator op) : base(base), op(op) {}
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