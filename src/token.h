#ifndef TOKEN_H
#define TOKEN_H

#define MAX 100

typedef enum {
    TOKEN_INT,
    TOKEN_PRINT,
    TOKEN_ID,
    TOKEN_NUM,
    TOKEN_ASSIGN,
    TOKEN_SEMI,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[50];
} Token;

// Declare globals (defined only in lexer.c)
extern Token tokens[MAX];
extern int tokenCount;

// Phase declarations
void lexer();
void parser();
void semantic();
void icg();

#endif
