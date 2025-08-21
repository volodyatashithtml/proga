#pragma once

#include "token.h"
#include "ast.h"

#include <stdio.h>

#define DEFAULT_ARG_SIZE 4

ASTNode *parse(const Token *);
ASTNode *parse_sum(const Token*, size_t*);
ASTNode *parse_mul(const Token*, size_t*);
ASTNode *parse_pow(const Token*, size_t*);
ASTNode *parse_unary(const Token*, size_t*);
ASTNode *parse_base(const Token*, size_t*);
ASTNode *parse_number(const Token*, size_t*);
ASTNode *parse_var(const Token*, size_t*);
ASTNode *parse_group(const Token*, size_t*);
ASTNode *parse_func(const char*, const Token*, size_t*);

Token prev(const Token*, size_t*);

int match(TokenType, const Token*, size_t*);
void consume(TokenType, const Token*, size_t*);

// Implementation

ASTNode *parse(const Token *tokens) {
    size_t index = 0;
    return parse_sum(tokens, &index);
}

ASTNode *parse_sum(const Token *tokens, size_t *index) {
    ASTNode *left = parse_mul(tokens, index);
    while (match(TOKEN_PLUS, tokens, index) || match(TOKEN_MINUS, tokens, index)) {
        Token op = prev(tokens, index);
        ASTNode *right = parse_mul(tokens, index);
        left = create_binary(op.type, op.value, left, right); 
    }
    return left;
}

ASTNode *parse_mul(const Token *tokens, size_t *index) {
    ASTNode *left = parse_pow(tokens, index);
    while (match(TOKEN_STAR, tokens, index) || match(TOKEN_SLASH, tokens, index)) {
        Token op = prev(tokens, index);
        ASTNode *right = parse_pow(tokens, index);
        left = create_binary(op.type, op.value, left, right);
    }
    return left;
}

ASTNode *parse_pow(const Token *tokens, size_t *index) {
    ASTNode *left = parse_unary(tokens, index);
    if (match(TOKEN_CARET, tokens, index)) {
        Token op = prev(tokens, index);
        ASTNode *right = parse_pow(tokens, index);
        left = create_binary(op.type, op.value, left, right);
    }
    return left;
}

ASTNode *parse_unary(const Token *tokens, size_t *index) {
    if (match(TOKEN_PLUS, tokens, index) || match(TOKEN_MINUS, tokens, index)) {
        Token op = prev(tokens, index);
        ASTNode *operand = parse_unary(tokens, index);                                                                                                  
        return create_unary(op.type, op.value, operand); 
    }
    return parse_base(tokens, index);
}

ASTNode *parse_base(const Token *tokens, size_t *index) {
    if (match(TOKEN_NUM, tokens, index)) {
        return parse_number(tokens, index);
    }

    if (match(TOKEN_LPAREN, tokens, index)) {
        return parse_group(tokens, index);
    }

    if (match(TOKEN_ID, tokens, index)) {
        const char *name = prev(tokens, index).value;
        if (match(TOKEN_LPAREN, tokens, index)) {
            return parse_func(name, tokens, index);
        }
        return parse_var(tokens, index);
    }


    fprintf(stderr, "Unexpected token: %s\n", tokens[*index].value);
    exit(1);
}

ASTNode *parse_number(const Token *tokens, size_t *index) {
    const char *number = prev(tokens, index).value;
    return create_number(number);
}

ASTNode *parse_var(const Token *tokens, size_t *index) {
    const char *var = prev(tokens, index).value;
    return create_var(var);
}

ASTNode *parse_group(const Token *tokens, size_t *index) {
    ASTNode *group = parse_sum(tokens, index);
    consume(TOKEN_RPAREN, tokens, index);
    return create_group(group);
}

ASTNode *parse_func(const char *name, const Token *tokens, size_t *index) {    
    size_t n = DEFAULT_ARG_SIZE, i = 0;
    ASTNode **args = (ASTNode**) calloc(n, sizeof(ASTNode*));
    if (tokens[*index].type != TOKEN_RPAREN) {
        do {
            if (i == n - 1) {
                n += DEFAULT_ARG_SIZE;
                args = (ASTNode **) realloc(args, sizeof(ASTNode*) * n);
            }
            args[i] = parse_sum(tokens, index);
            ++i;
        } while (match(TOKEN_COMMA, tokens, index));
        args[i] = NULL;
    }
    consume(TOKEN_RPAREN, tokens, index);
    return create_func(name, i, args);
}


int match(TokenType type, const Token* tokens, size_t* index) {
    if (type == tokens[*index].type) {
        ++*index;
        return 1;
    }
    return 0;
}

void consume(TokenType type, const Token* tokens, size_t* index) {
    if (!match(type, tokens, index)) {
        fprintf(stderr, "Unexpected token %d, exptected %d\n", tokens[*index].type, type);
        exit(1);
    }
}

Token prev(const Token* tokens, size_t* index) {
    return tokens[*index - 1];
}