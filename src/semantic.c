#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "token.h"

typedef struct { char name[50]; int value; } Symbol;

Symbol symTable[MAX];
int symCount = 0;

int findSymbol(const char *name) {
    for (int i = 0; i < symCount; i++) if (strcmp(symTable[i].name, name) == 0) return i;
    return -1;
}

void semantic() {
    printf("\n--- SEMANTIC ANALYSIS ---\n");
    int i = 0;

    while (i < tokenCount) {
        if (tokens[i].type == TOKEN_INT) {
            char var[50]; strcpy(var, tokens[i+1].value);
            int val = atoi(tokens[i+3].value);
            if (findSymbol(var) != -1) printf("Semantic Error: '%s' redeclared\n", var);
            else {
                strcpy(symTable[symCount].name, var);
                symTable[symCount].value = val;
                symCount++;
                printf("Declared %s=%d\n", var, val);
            }
            i += 5;
        } else if (tokens[i].type == TOKEN_PRINT) {
            char var[50]; strcpy(var, tokens[i+1].value);
            int pos = findSymbol(var);
            if (pos == -1) printf("Semantic Error: '%s' not declared\n", var);
            else printf("Print OK: %s=%d\n", var, symTable[pos].value);
            i += 3;
        } else i++;
    }

    printf("\n--- SYMBOL TABLE ---\n");
    for (int j = 0; j < symCount; j++)
        printf("%s=%d\n", symTable[j].name, symTable[j].value);
}
