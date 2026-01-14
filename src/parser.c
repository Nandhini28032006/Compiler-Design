#include <stdio.h>
#include "token.h"

int current = 0;

void match(TokenType type) {
    if (current < tokenCount && tokens[current].type == type) current++;
    else {
        printf("Syntax Error near '%s'\n", tokens[current].value);
        current++;
    }
}

void declaration() {
    match(TOKEN_INT);
    match(TOKEN_ID);
    match(TOKEN_ASSIGN);
    match(TOKEN_NUM);
    match(TOKEN_SEMI);
    printf("Parsed declaration\n");
}

void print_stmt() {
    match(TOKEN_PRINT);
    match(TOKEN_ID);
    match(TOKEN_SEMI);
    printf("Parsed print statement\n");
}

void statement() {
    if (tokens[current].type == TOKEN_INT) declaration();
    else if (tokens[current].type == TOKEN_PRINT) print_stmt();
    else current++;
}

void parser() {
    printf("\n--- SYNTAX ANALYSIS ---\n");
    current = 0;
    while (current < tokenCount) statement();
}
