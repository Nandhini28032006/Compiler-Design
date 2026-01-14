#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "token.h"

// Global token array and counter (defined only here)
Token tokens[MAX];
int tokenCount = 0;

// Helper to add a token
void addToken(TokenType type, const char *value) {
    tokens[tokenCount].type = type;
    strcpy(tokens[tokenCount].value, value);
    tokenCount++;
}

// Check if the string is a keyword
TokenType checkKeyword(const char *str) {
    if (strcmp(str, "int") == 0) return TOKEN_INT;
    if (strcmp(str, "print") == 0) return TOKEN_PRINT;
    return TOKEN_ID;
}

// Lexical Analyzer
void lexer() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Cannot open input.txt\n");
        return;
    } else {
        printf("Input file opened successfully\n");  // Debug line
    }

    char ch, buffer[50];
    int i = 0;

    while ((ch = fgetc(fp)) != EOF) {
        if (isspace(ch)) continue;

        // Identifier or keyword
        if (isalpha(ch)) {
            buffer[i++] = ch;
            while (isalnum(ch = fgetc(fp))) buffer[i++] = ch;
            buffer[i] = '\0';
            i = 0;
            ungetc(ch, fp);  // Put back last read char
            addToken(checkKeyword(buffer), buffer);
        }
        // Number
        else if (isdigit(ch)) {
            buffer[i++] = ch;
            while (isdigit(ch = fgetc(fp))) buffer[i++] = ch;
            buffer[i] = '\0';
            i = 0;
            ungetc(ch, fp);
            addToken(TOKEN_NUM, buffer);
        }
        // Operators and delimiters
        else {
            switch(ch) {
                case '=': addToken(TOKEN_ASSIGN, "="); break;
                case ';': addToken(TOKEN_SEMI, ";"); break;
                default: addToken(TOKEN_UNKNOWN, "UNKNOWN"); break;
            }
        }
    }

    fclose(fp);

    // Print tokens
    printf("\n--- LEXICAL ANALYSIS ---\n");
    for (int j = 0; j < tokenCount; j++)
        printf("<%d,%s>\n", tokens[j].type, tokens[j].value);
}
