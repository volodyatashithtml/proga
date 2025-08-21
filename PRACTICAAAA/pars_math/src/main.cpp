#include <iostream>

#include "expression.hpp"

int main() {

	// Expression expr("sin( * x) + 1");
	Expression expr("sin(x^2) + cos(x^2)");

	VarMap vars = {
		{"x", 0.5}
	};


	
	std::cout << expr.evaluate(vars) << std::endl;
	return 0;
}