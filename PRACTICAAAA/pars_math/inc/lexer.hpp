#pragma once

#include "token.hpp"

#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <stdexcept>

class Lexer {
public:
	static std::vector<Token> tokenize(const std::string&);
private:

	std::string input;
	std::size_t index = 0;

	Lexer(const std::string& input) : input(input) {}

	std::vector<Token> tokenize();

	Token extract();
	Token extract_id();
	Token extract_num();
	Token extract_op();
};


