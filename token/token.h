#pragma once

typedef enum {
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULT,
    TOKEN_DIV,
    TOKEN_POW,
    TOKEN_LPAREN,
    TOKEN_RPAREN,


    TOKEN_NUM,
    TOKEN_ID,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;