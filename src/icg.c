#include <stdio.h>
#include "token.h"

int tempCount = 1;

void newTemp(char *t) { sprintf(t, "t%d", tempCount++); }

void icg() {
    printf("\n--- INTERMEDIATE CODE ---\n");
    int i = 0;

    while (i < tokenCount) {
        if (tokens[i].type == TOKEN_INT) {
            char t[10]; newTemp(t);
            printf("%s=%s\n", t, tokens[i+3].value);
            printf("%s=%s\n", tokens[i+1].value, t);
            i += 5;
        } else if (tokens[i].type == TOKEN_PRINT) {
            printf("print %s\n", tokens[i+1].value);
            i += 3;
        } else i++;
    }
}
