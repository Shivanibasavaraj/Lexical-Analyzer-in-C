
#include "lexer.h"

int main(int argc, char *argv[])
{
    FILE *fp;

    if (argc != 2)
    {
        printf("Usage: ./lexer <source_file.c>\n");
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        perror("Error opening source file");
        return 1;
    }

    analyse_file(fp);

    fclose(fp);

    return 0;
}
