
# Lexical Analyser in C

## Description
A lexical analyser is the first phase of a compiler.
It reads source code and classifies character sequences
into meaningful tokens.

## Features
- Keyword identification
- Identifier identification
- Integer and floating constant identification
- Operator identification
- Opening and closing brace identification
- Delimiter identification
- String and character literal recognition
- Single-line and multiline comment handling
- Invalid token detection

## Technologies
- C Programming
- GCC Compiler
- VS Code

## Project Structure
- main.c
- lexer.c
- lexer.h
- sample.c

## Compilation
gcc -Wall -Wextra main.c lexer.c -o lexer

## Execution
./lexer sample.c
