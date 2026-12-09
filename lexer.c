
#include "lexer.h"

/* Reserved data keywords */
static const char *res_kwords_data[] =
{
    "const", "volatile", "extern", "auto", "register",
    "static", "signed", "unsigned", "short", "long",
    "double", "char", "int", "float", "struct",
    "union", "enum", "void", "typedef",
    NULL
};

/* Reserved non-data keywords */
static const char *res_kwords_non_data[] =
{
    "goto", "return", "continue", "break",
    "if", "else", "for", "while", "do",
    "switch", "case", "default", "sizeof",
    NULL
};

/* Operators */
static const char operators[] = "+-*/%=<>!&|^~";

/* Symbols */
static const char symbols[] = "(){}[];,:";

/* Multi-character operators */
static const char *multi_operators[] =
{
    "++", "--", "+=", "-=", "*=", "/=", "%=",
    "==", "!=", "<=", ">=", "&&", "||",
    "&=", "|=", "^=", "<<", ">>",
    NULL
};

/* Token names */
static const char *token_names[] =
{
    "KEYWORD",
    "IDENTIFIER",
    "CONSTANT",
    "OPERATOR",
    "O_BRACE",
    "C_BRACE",
    "DELIMITER",
    "STRING_LITERAL",
    "CHAR_LITERAL",
    "INVALID"
};

/* Check keyword */
int is_keyword(const char *word)
{
    int i;

    for (i = 0; res_kwords_data[i] != NULL; i++)
    {
        if (strcmp(word, res_kwords_data[i]) == 0)
            return 1;
    }

    for (i = 0; res_kwords_non_data[i] != NULL; i++)
    {
        if (strcmp(word, res_kwords_non_data[i]) == 0)
            return 1;
    }

    return 0;
}

/* Check identifier */
int is_identifier(const char *word)
{
    int i;

    if (word[0] == '\0')
        return 0;

    if (!isalpha((unsigned char)word[0]) && word[0] != '_')
        return 0;

    for (i = 1; word[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)word[i]) && word[i] != '_')
            return 0;
    }

    if (is_keyword(word))
        return 0;

    return 1;
}

/* Check integer or floating constant */
int is_constant(const char *word)
{
    int i;
    int dot_count = 0;
    int digit_count = 0;

    if (word[0] == '\0')
        return 0;

    for (i = 0; word[i] != '\0'; i++)
    {
        if (isdigit((unsigned char)word[i]))
        {
            digit_count++;
        }
        else if (word[i] == '.')
        {
            dot_count++;

            if (dot_count > 1)
                return 0;
        }
        else
        {
            return 0;
        }
    }

    return digit_count > 0;
}

/* Check operator character */
int is_operator(char ch)
{
    return strchr(operators, ch) != NULL;
}

/* Check symbol */
int is_symbol(char ch)
{
    return strchr(symbols, ch) != NULL;
}

/* Classify opening brace */
int is_open_brace(char ch)
{
    return ch == '(' || ch == '{' || ch == '[';
}

/* Classify closing brace */
int is_close_brace(char ch)
{
    return ch == ')' || ch == '}' || ch == ']';
}

/* Classify delimiter */
int is_delimiter(char ch)
{
    return ch == ';' || ch == ',' || ch == ':';
}

/* Print token */
static void print_token(const char *lexeme, TokenType type)
{
    printf("%-20s %-20s\n", lexeme, token_names[type]);
}

/* Check whether a multi-character operator exists */
static int is_multi_operator(const char *word)
{
    int i;

    for (i = 0; multi_operators[i] != NULL; i++)
    {
        if (strcmp(word, multi_operators[i]) == 0)
            return 1;
    }

    return 0;
}

/* Read identifier or keyword */
static void read_word(FILE *fp, int ch)
{
    char word[MAX_TOKEN_SIZE];
    int i = 0;

    do
    {
        if (i < MAX_TOKEN_SIZE - 1)
            word[i++] = (char)ch;

        ch = fgetc(fp);

    } while (ch != EOF &&
             (isalnum((unsigned char)ch) || ch == '_'));

    word[i] = '\0';

    if (ch != EOF)
        ungetc(ch, fp);

    if (is_keyword(word))
        print_token(word, KEYWORD);
    else if (is_identifier(word))
        print_token(word, IDENTIFIER);
    else
        print_token(word, INVALID);
}

/* Read integer or floating constant */
static void read_number(FILE *fp, int ch)
{
    char number[MAX_TOKEN_SIZE];
    int i = 0;

    while (ch != EOF &&
           (isdigit((unsigned char)ch) || ch == '.'))
    {
        if (i < MAX_TOKEN_SIZE - 1)
            number[i++] = (char)ch;

        ch = fgetc(fp);
    }

    number[i] = '\0';

    if (ch != EOF)
        ungetc(ch, fp);

    if (is_constant(number))
        print_token(number, CONSTANT);
    else
        print_token(number, INVALID);
}

/* Read string literal */
static void read_string(FILE *fp)
{
    char str[MAX_TOKEN_SIZE];
    int ch;
    int i = 0;
    int closed = 0;

    str[i++] = '"';

    while ((ch = fgetc(fp)) != EOF)
    {
        if (i < MAX_TOKEN_SIZE - 2)
            str[i++] = (char)ch;

        if (ch == '\\')
        {
            ch = fgetc(fp);

            if (ch == EOF)
                break;

            if (i < MAX_TOKEN_SIZE - 2)
                str[i++] = (char)ch;
        }
        else if (ch == '"')
        {
            closed = 1;
            break;
        }
        else if (ch == '\n')
        {
            break;
        }
    }

    str[i] = '\0';

    print_token(str, closed ? STRING_LITERAL : INVALID);
}

/* Read character literal */
static void read_character(FILE *fp)
{
    char str[MAX_TOKEN_SIZE];
    int ch;
    int i = 0;
    int closed = 0;
    int char_count = 0;

    str[i++] = '\'';

    while ((ch = fgetc(fp)) != EOF && ch != '\n')
    {
        if (i < MAX_TOKEN_SIZE - 2)
            str[i++] = (char)ch;

        if (ch == '\\')
        {
            ch = fgetc(fp);

            if (ch == EOF || ch == '\n')
                break;

            if (i < MAX_TOKEN_SIZE - 2)
                str[i++] = (char)ch;

            char_count++;
        }
        else if (ch == '\'')
        {
            closed = 1;
            break;
        }
        else
        {
            char_count++;
        }
    }

    str[i] = '\0';

    print_token(str,
                (closed && char_count == 1) ?
                CHAR_LITERAL : INVALID);
}

/* Read operators using lookahead */
static void read_operator(FILE *fp, int first)
{
    char op[4];
    int second;
    int third;

    op[0] = (char)first;
    op[1] = '\0';

    second = fgetc(fp);

    if (second != EOF && is_operator((char)second))
    {
        op[1] = (char)second;
        op[2] = '\0';

        third = fgetc(fp);

        if (third != EOF && is_operator((char)third))
        {
            op[2] = (char)third;
            op[3] = '\0';

            if (is_multi_operator(op))
            {
                print_token(op, OPERATOR);
                return;
            }

            ungetc(third, fp);
        }

        if (is_multi_operator(op))
        {
            print_token(op, OPERATOR);
            return;
        }

        ungetc(second, fp);
    }
    else if (second != EOF)
    {
        ungetc(second, fp);
    }

    print_token(op, OPERATOR);
}

/* Main lexical analyser */
void analyse_file(FILE *fp)
{
    int ch;
    int next;

    printf("\n%-20s %-20s\n", "LEXEME", "TOKEN");
    printf("----------------------------------------\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        /* Ignore whitespace */
        if (isspace((unsigned char)ch))
            continue;

        /* Identifier or keyword */
        if (isalpha((unsigned char)ch) || ch == '_')
        {
            read_word(fp, ch);
        }

        /* Numeric constant */
        else if (isdigit((unsigned char)ch) || ch == '.')
        {
            if (ch == '.')
            {
                next = fgetc(fp);

                if (next != EOF && isdigit((unsigned char)next))
                {
                    ungetc(next, fp);
                    read_number(fp, ch);
                }
                else
                {
                    if (next != EOF)
                        ungetc(next, fp);

                    print_token(".", INVALID);
                }
            }
            else
            {
                read_number(fp, ch);
            }
        }

        /* String literal */
        else if (ch == '"')
        {
            read_string(fp);
        }

        /* Character literal */
        else if (ch == '\'')
        {
            read_character(fp);
        }

        /* Comments and division operator */
        else if (ch == '/')
        {
            next = fgetc(fp);

            if (next == '/')
            {
                while ((ch = fgetc(fp)) != EOF && ch != '\n')
                    ;
            }
            else if (next == '*')
            {
                int previous = 0;

                while ((ch = fgetc(fp)) != EOF)
                {
                    if (previous == '*' && ch == '/')
                        break;

                    previous = ch;
                }
            }
            else
            {
                if (next != EOF)
                    ungetc(next, fp);

                read_operator(fp, '/');
            }
        }

        /* Other operators */
        else if (is_operator((char)ch))
        {
            read_operator(fp, ch);
        }

        /* Braces */
        else if (is_open_brace((char)ch))
        {
            char temp[2] = {(char)ch, '\0'};
            print_token(temp, O_BRACE);
        }
        else if (is_close_brace((char)ch))
        {
            char temp[2] = {(char)ch, '\0'};
            print_token(temp, C_BRACE);
        }

        /* Delimiters */
        else if (is_delimiter((char)ch))
        {
            char temp[2] = {(char)ch, '\0'};
            print_token(temp, DELIMITER);
        }

        /* Unknown character */
        else
        {
            char temp[2] = {(char)ch, '\0'};
            print_token(temp, INVALID);
        }
    }
}
