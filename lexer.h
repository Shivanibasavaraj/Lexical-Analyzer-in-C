
#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 100

typedef enum
{
    KEYWORD,
    IDENTIFIER,
    CONSTANT,
    OPERATOR,
    O_BRACE,
    C_BRACE,
    DELIMITER,
    STRING_LITERAL,
    CHAR_LITERAL,
    INVALID
} TokenType;

typedef struct
{
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

void analyse_file(FILE *fp);

#endif
