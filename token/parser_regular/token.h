#pragma once

typedef enum {
    TOKEN_PIPE,      // |
    TOKEN_QUESTION,  // ?
    TOKEN_PLUS,      // +
    TOKEN_STAR,      // *
    TOKEN_DOT,       // .
    TOKEN_CARET,     // ^
    TOKEN_AMPERSAND, // &

    TOKEN_LPAREN,  // (
    TOKEN_RPAREN,  // )
    TOKEN_LBRACE,  // {
    TOKEN_RBRACE,  // } 
    TOKEN_LBRACKET,  // [
    TOKEN_RBRACKET,  // ]
    TOKEN_MULTIDOT,
    TOKEN_CHAR,
    TOKEN_ESCAPE,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    const char *value;
} Token;