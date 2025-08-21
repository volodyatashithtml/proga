#include <iostream>
#include "expression.hpp"

int main() {
	auto nd1 = new NumNode(2);
	auto nd2 = new VarNode("x");
	auto nd3 = new BinaryNode(nd1, nd2, BinaryNode::Mul);
	auto nd4 = new FuncNode("sin", {nd3});

	auto nd5 = new NumNode(1);
	auto nd6 = new BinaryNode(nd4, nd5, BinaryNode::Add);

	Expression expr(nd6);

	VarMap vars = {
		{"x", 0.5}
	};

	std::cout << expr.evaluate(vars) << std::endl;
	std::cout << std::sin(2 * 0.5) + 1 << std::endl;
	return 0;
}