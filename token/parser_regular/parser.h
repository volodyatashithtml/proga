#pragma once

#include "token.h"
#include "ast.h"

#include <stdio.h>

#define DEFAULT_ARG_SIZE 4

ASTNode *parse(const Token *);
ASTNode *parse_alter(const Token*, size_t*);
ASTNode *parse_concat(const Token*, size_t*);
ASTNode *parse_quantifier(const Token*, size_t*);
ASTNode *parse_base(const Token*, size_t*);
ASTNode *parse_escape(const Token*, size_t*);
ASTNode *parse_group(const Token*, size_t*);
ASTNode *parse_class(const Token*, size_t*);

Token prev(const Token*, size_t*);

int match(TokenType, const Token*, size_t*);
int check(TokenType, const Token*, size_t*);
void consume(TokenType, const Token*, size_t*);

// Implementation

const char metachars[] = "+*?(){}[].^&\\|";

const range SPACE = {' ', ' '};

enum {
    SPACE, TAB, NEWLINE, SMALL_ALPHA, BIG_ALPHA, NUMBER
};

const range const_ranges[] = {
    {' ', ' '}, {'\t', '\t'}, {'\n', '\n'}, {'a', 'z'}, {'A', 'Z'}, {'0', '9'}
};



ASTNode *parse(const Token *tokens) {
    size_t index = 0;
    return parse_alter(tokens, &index);
}

ASTNode *parse_alter(const Token *tokens, size_t *index) {
    ASTNode *left = parse_concat(tokens, index);
    while (match(TOKEN_PIPE, tokens, index)) {
        ASTNode *right = parse_concat(tokens, index);
        left = create_binary(1, left, right); 
    }
    return left;
}

ASTNode *parse_concat(const Token *tokens, size_t *index) {
    ASTNode *left = parse_quantifier(tokens, index);
    while (!check(TOKEN_END, tokens, index)) {
        ASTNode *right = parse_quantifier(tokens, index);
        left = create_binary(0, left, right);
    }
    return left;
}

ASTNode *parse_quantifier(const Token *tokens, size_t *index) {
    ASTNode *base = parse_base(tokens, index);
    while (1) {
        switch (tokens[*index].type) {
            case TOKEN_QUESTION:
                base = create_quantifier(0, 1, 0, base); break;
            case TOKEN_STAR:
                base = create_quantifier(0, 0, 1, base); break;
            case TOKEN_PLUS:
                base = create_quantifier(1, 0, 1, base); break;
            case TOKEN_LBRACE:
            default: break;
        }
    }
    return base;
}



ASTNode *parse_base(const Token *tokens, size_t *index) {
    if (match(TOKEN_CHAR, tokens, index)) {
        return create_char(prev(tokens, index).value[0]);
    }

    if (match(TOKEN_ESCAPE, tokens, index)) {
        return parse_escape(tokens, index);
    }

    if (match(TOKEN_LPAREN, tokens, index)) {
        return parse_group(tokens, index);
    }

    if (match(TOKEN_LBRACKET, tokens, index)) {
        return parse_class(tokens, index);
    }


    fprintf(stderr, "Unexpected token: %s\n", tokens[*index].value);
    exit(1);
}

ASTNode *parse_escape(const Token *tokens, size_t *index) {
    char c = prev(tokens, index).value[0];
    switch (c) {
        case 's':
            size_t size = 3;
            range *r = (range*) malloc(size * sizeof(range));

            for (int i = SPACE; i <= NEWLINE; ++i) {
                r[i] = const_ranges[i];
            }
            return create_class(0, size, r);
        case 'S':
            size_t size = 3;
            range *r = (range*) malloc(size * sizeof(range));
            for (int i = SPACE; i <= NEWLINE; ++i) {
                r[i] = const_ranges[i];
            }
            return create_class(1, size, r);
        case 'w':
            size_t size = 2;
            range *r = (range*) malloc(size * sizeof(range));
            r[0] = const_ranges[BIG_ALPHA];
            r[1] = const_ranges[SMALL_ALPHA];
            return create_class(0, size, r);               
        case 'W':
            size_t size = 2;
            range *r = (range*) malloc(size * sizeof(range));
            r[0] = const_ranges[BIG_ALPHA];
            r[1] = const_ranges[SMALL_ALPHA];
            return create_class(1, size, r);
        case 'd':
            size_t size = 1;
            range *r = (range*) malloc(size * sizeof(range));
            r[0] = const_ranges[NUMBER];
            return create_class(0, size, r);
        case 'D':
            size_t size = 1;
            range *r = (range*) malloc(size * sizeof(range));
            r[0] = const_ranges[NUMBER];
            return create_class(1, size, r);
        default:
            if (strchr(metachars, c) != NULL) {
                return create_char(c);
            }
            fprintf(stderr, "Invalid escaped char: \\%c", c);
            exit(1);
    }
}

ASTNode *parse_group(const Token *tokens, size_t *index) {
    ASTNode *group = parse_sum(tokens, index);
    consume(TOKEN_RPAREN, tokens, index);
    return create_group(group);
}

ASTNode *parse_class(const Token *tokens, size_t *index) {
    int neg = 0;
    if (match(TOKEN_CARET, tokens, index)) {
        neg = 1;
    }

    while (1) {
        if (check(TOKEN_RBRACKET, tokens, index)) {
            break;
        }

        range *ranges = (range*) malloc(32 * sizeof(range));
        size_t i = 0;
        if (match(TOKEN_CHAR, tokens, index)) {
            char l = prev(tokens, index).value[0];
            if (match(TOKEN_MULTIDOT, tokens, index)) {
                if (match(TOKEN_CHAR, tokens, index)) {
                    char r = prev(tokens, index).value[0];
                    if (r < l) {
                        fprintf(stderr, "Invalid range");
                        exit(1);
                    }
                    ranges[i].l = l;
                    ranges[i].r = r;
                    ++i;
                } else {
                    fprintf(stderr, "Not finished range");
                    exit(1);
                }
            }
        }
    }

    consume(TOKEN_RBRACKET, tokens, index);
}


int match(TokenType type, const Token* tokens, size_t* index) {
    if (type == tokens[*index].type) {
        ++*index;
        return 1;
    }
    return 0;
}

int check(TokenType type, const Token* tokens, size_t* index) {
    if (type == tokens[*index].type) {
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