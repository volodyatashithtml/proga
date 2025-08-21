#pragma once


#include "ast.hpp"
#include "token.hpp"


#include <string>
#include <vector>
#include <stdexcept>

class Parser {
public:
    static ASTNode *parse(const std::vector<Token> &);
private:
    std::vector<Token> tokens;
    std::size_t index = 0;
    Parser(const std::vector<Token> &tokens) : tokens(tokens) {}


    ASTNode *parse();
    ASTNode *parse_sum();
    ASTNode *parse_mul();
    ASTNode *parse_pow();
    ASTNode *parse_unary();
    ASTNode *parse_atom();
    ASTNode *parse_group();
    ASTNode *parse_func();

    Token peek() const noexcept; //достаем токен
    void advance() noexcept; //продвигаем итератор
    bool match(TokenType) noexcept; // проверка
    void except(TokenType, const std::string&); // поглощение текущего токена
};

ASTNode *Parser::parse(const std::vector<Token> &tokens){
    Parser parser(tokens);
    return parser.parse();
}

ASTNode *Parser::parse() {
    return parse_sum();
}


ASTNode *Parser::parse_sum() {
    auto lhs = parse_mul();

    while(match(TokenType:: PLUS) || match(TokenType:: MINUS))
}








Token Parser::peek(std::size_t offset) const noexcept {
    return tokens[index];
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

void Parser::except(TokenType type, const std::string &message) {
    if(!match(type)) {
        throw std::runtime_error(message);
    }
} 