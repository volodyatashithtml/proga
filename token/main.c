
#include <stdio.h>

#include "lexer.h"

int main() {
    const char input[] = "4 * x + 5 * sin(x)";
    Token *tokens = tokenize(input);
    size_t i = 0;
    while (tokens[i].type != TOKEN_END) {
        printf("token %ld - %s\n", i, tokens[i].value);
        ++i;
    }
}
