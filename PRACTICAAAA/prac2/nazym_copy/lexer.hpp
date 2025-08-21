#pragma once 
#include "token.hpp"

#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <unordered_map>

class Lexer {
public:
    // Lexer(const std::string &input): input(input) {}

    // std::vector<Token> tokenize () {
    //     std::vector<Token> tokens;

    //     while (true) {

    //     }

    //     return tokens;
    // }



    static std::vector<Token> tokenize (const std::string &);
    //точка входа
private:
    std::string input;
    std::size_t index = 0;

    Lexer(const std::string &input): input(input) {}

    std::vector<Token> tokenize();

    Token extract();
    Token extract_id();
    Token extract_num();
    Token extract_op();
    //уже действуем
};


std::vector<Token> Lexer::tokenize(const std::string &input){
    Lexer lexer(input);
    return lexer.tokenize();
}

std::vector<Token> Lexer::tokenize(){
    std::vector<Token> tokens;

    while(true){
        tokens.push_back(extract());
    }

    return tokens;
    
}

Token Lexer::extract() {
    while (std::isspace(input[index])) ++index;


    if (index >= input.length()) {
        return {TokenType::END};
    }

    if(std::isalpha(input[index]) || input[index] == '_'){
        return extract_id();
    }

    if(std::isdigit(input[index]) || input[index] == '.') {
        return extract_num();
    }

    return extract_op();

}


Token Lexer::extract_id() {
    auto start = index;
    while (std::isalnum(input[index]) || input[index] == '_') ++index;
    return {TokenType::ID, std::string(input, start, index - start)};
}

Token Lexer::extract_num() {

    auto start = index;

    while (std::isdigit(input[index])) ++index;

    if (input[index] == '.') {
        ++index;
        while (std::isdigit(input[index])) ++index;

        if (index - start == 1){
            throw std::runtime_error("Invalid use of .");
        }

    }

    return {TokenType::NUM, std::string(input, start, index - start)};
    
}

Token Lexer::extract_op() {

    static const std::unordered_map<char, TokenType> operators ={
        {"+", TokenType::PLUS}, {"-", TokenType::MINUS}, 
        {"*", TokenType::STAR}, {"/", TokenType::SLASH}, 
        {"^", TokenType::CARET},
         {",", TokenType::COMMA}, 
        {"(", TokenType::LPAREN}, {")", TokenType::RPAREN}

    };
    if (auto it = operators.find(input[index]); it != operators.end()){
        ++index;
        return {it -> second};
    }

    throw std::runtime_error("Unexcepted symbol " + std::string())


}

/*
//
1) 
Lexer lexer(input);
auto tokens = lexer.tokenize();

2) 
auto tokens = Lexer::tokenize(input);

*/