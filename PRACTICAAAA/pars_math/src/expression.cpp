#include "expression.hpp"

#include "token.hpp"
#include "lexer.hpp"
#include "parser.hpp"

#include <stdexcept>
#include <cmath>
#include <numbers>

Expression::Expression(const std::string& input) {
	auto tokens = Lexer::tokenize(input);
	root = Parser::parse(tokens);
}

double Expression::evaluate() const {
	return evaluate_helper(this->root, {}, {});
}

double Expression::evaluate(const VarMap& vars) const {
	return evaluate_helper(this->root, vars, {});
}

double Expression::evaluate(const FuncMap& funcs) const {
	return evaluate_helper(this->root, {}, funcs);
}

double Expression::evaluate(const VarMap& vars, const FuncMap& funcs) const {
	return evaluate_helper(this->root, vars, funcs);
}

double Expression::evaluate_helper(ASTNode *node, const VarMap& vars, const FuncMap& funcs) const {

	static const FuncMap builtint_funcs = {
		{"sin", [](const std::vector<double>& args) -> double {
			if (args.size() != 1) {
				throw std::invalid_argument("Invalid number of arguments\n");
			}
			return std::sin(args[0]);
		}},
		{"pow", [](const std::vector<double>& args) -> double {
			if (args.size() != 2) {
				throw std::invalid_argument("Invalid number of arguments\n");
			}
			return std::pow(args[0], args[1]);
		}},
	};

	static const VarMap constants = {
		{"pi", std::numbers::pi}, {"e", std::numbers::e}
	};


	if (auto nd = dynamic_cast<BinaryNode*>(node); nd) {
		auto lhs = evaluate_helper(nd->left, vars, funcs);
		auto rhs = evaluate_helper(nd->right, vars, funcs);

		using enum BinaryNode::Operator;
		switch (nd->op) {
			case Add:
				return lhs + rhs;
			case Sub:
				return lhs - rhs;
			case Mul:
				return lhs * rhs;
			case Div:
				if (rhs == 0.) {
					throw std::logic_error("Division by zero\n");
				}
				return lhs / rhs;
			default:
				if (lhs < 0 || (lhs == 0 && rhs < 0)) {
					throw std::logic_error("Invalid arguments");
				}
				return std::pow(lhs, rhs);
		}
	}

	if (auto nd = dynamic_cast<UnaryNode*>(node); nd) {
		auto value = evaluate_helper(nd->base, vars, funcs);

		using enum UnaryNode::Operator;
		if (nd->op == Neg) {
			return -value;
		}
		return value;
	}

	if (auto nd = dynamic_cast<GroupNode*>(node); nd) {
		return evaluate_helper(nd->base, vars, funcs);
	}

	if (auto nd = dynamic_cast<FuncNode*>(node); nd) {

		std::vector<double> args;
		for (auto arg : nd->args) {
			args.push_back(evaluate_helper(arg, vars, funcs));
		}

		if (auto it = builtint_funcs.find(nd->id); it != builtint_funcs.end()) {
			return it->second(args);
		}

		if (auto it = funcs.find(nd->id); it != funcs.end()) {
			return it->second(args);
		}

		throw std::runtime_error("Undefined function");
	}

	if (auto nd = dynamic_cast<VarNode*>(node); nd) {

		if (auto it = constants.find(nd->id); it != constants.end()) {
			return it->second;
		}

		if (auto it = vars.find(nd->id); it != vars.end()) {
			return it->second;
		}
		throw std::runtime_error("Undefined variable\n");
	}

	auto nd = dynamic_cast<NumNode*>(node);
	return nd->value;
}
