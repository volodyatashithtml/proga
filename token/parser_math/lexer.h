#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

#include "token.h"

#define DEFAULT_SIZE 32

const char metachars[] = "+-*/^,()";

const char *operators[] = {

    "+", "-", "*", "/", "^", ",", "(", ")"
};

Token extract_id(const char* input, size_t *index) {
    size_t size = 0;
    while (isalpha(input[*index + size])) ++size;

    char *word = strndup(&input[*index], size);
    *index += size;
    Token token = {TOKEN_ID, word};
    return token;
}

Token extract_num(const char* input, size_t *index) {
    size_t size = 0;
    while (isdigit(input[*index + size])) ++size;

    if (input[*index + size] == '.') {
        ++size;
        while (isdigit(input[*index + size])) ++size;
    }

    char *num = strndup(&input[*index], size);
    *index += size;
    Token token = {TOKEN_NUM, num};
    return token;
}

Token extract_op(const char* input, size_t *index) {
    for (size_t i = 0; operators[i] != NULL; ++i) {
        if (strncmp(operators[i], &input[*index], strlen(operators[i])) == 0) {
            TokenType type = i;
            char *op = strndup(&input[*index], strlen(operators[i]));
            *index += strlen(operators[i]);
            Token token = {type, op};
            return token;
        }
    }
}

Token extract(const char* input, size_t *index) {
    while (input[*index] == ' ') ++*index;

    if (isalpha(input[*index])) {
        return extract_id(input, index);
    }

    if (isdigit(input[*index])) {
        return extract_num(input, index);
    }

    if (strchr(metachars, input[*index])) {
        return extract_op(input, index);
    }

    fprintf(stderr, "Unknown character\n");
    exit(0);
}

Token *tokenize(const char* input) {
    size_t index = 0, i = 0, n = DEFAULT_SIZE;
    Token *tokens = malloc(n * sizeof(Token));
    while (input[index] != '\0') {
        if (i == n - 1) {
            n += DEFAULT_SIZE;
            tokens = realloc(tokens, n * sizeof(Token));
        }
        tokens[i++] = extract(input, &index);
    }
    Token token = {TOKEN_END, ""};
    tokens[i] = token;
    return tokens;
}

/*


<expr> = <term> | <term> '+'/'-' <expr>
<term> = <factor> | <factor> '*'/'/' <term>
<factor> = <unary> | <unary> '^' <factor>
<unary> = <base> | '+'/'-' <unary>
<base> = <number> | <var> | <group> / <func>

<group> = '(' <expr> ')' | <func>
<func> = <var> '('{<expr>,}*')'


*/