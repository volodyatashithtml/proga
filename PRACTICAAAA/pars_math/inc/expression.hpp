#pragma once

#include "ast.hpp"

#include <unordered_map>
#include <functional>

using VarMap = std::unordered_map<std::string, double>;
using FuncMap = std::unordered_map<std::string, std::function<double(const std::vector<double>&)>>;

class Expression {
public:
	Expression(ASTNode *node) : root(node) {}
	Expression(const std::string&);
	

	double evaluate() const;
	double evaluate(const VarMap&) const;
	double evaluate(const FuncMap&) const;
	double evaluate(const VarMap&, const FuncMap&) const;
	std::string to_string() const;
private:
	ASTNode *root;

	double evaluate_helper(ASTNode *, const VarMap&, const FuncMap&) const;
};
