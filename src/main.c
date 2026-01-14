#include <stdio.h>
#include "token.h"

int main() {
    printf("Mini Compiler Started\n");

    lexer();
    parser();
    semantic();
    icg();

    return 0;
}

