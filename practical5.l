%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
    
int line_no = 1;

char symbol_table[100][50];
int sym_count = 0;

void add_to_symbol_table(char *id) {
    /* Check for duplicates before adding */
    for(int i = 0; i < sym_count; i++) {
        if(strcmp(symbol_table[i], id) == 0) {
            return; 
        }
    }
    strcpy(symbol_table[sym_count], id);
    sym_count++;
}
%}

/* DEFINITIONS */
DIGIT       [0-9]
LETTER      [a-zA-Z]
ID          (_|{LETTER})({LETTER}|{DIGIT}|_)*
NUMBER      {DIGIT}+(\.{DIGIT}+)?
CHAR_CONST  '[^']'
WHITESPACE  [ \t\r]

%%

\n { line_no++; }

{WHITESPACE}+ { /* Ignore whitespace */ }

    /* COMMENTS */
"//".* { /* Ignore single-line comments */ }
"/*"([^*]|\*+[^*/])*\*+"/"  { /* Ignore multi-line comments */ }

    /* KEYWORDS (Expanded based on your reference) */
"int"|"float"|"char"|"return"|"if"|"else"|"while"|"for"|"void"|"double"|"long"|"struct"|"break"|"continue" { 
    printf("Keyword: %s\n", yytext); 
}

    /* OPERATORS (Added !=, %, . from your reference) */
"+"|"-"|"*"|"/"|"="|"<"|">"|"%"|"."|"=="|"!="|"<="|">=" { 
    printf("Operator: %s\n", yytext); 
}

    /* PUNCTUATION (Added &) */
[,;(){}\[\]&] { 
    printf("Punctuation: %s\n", yytext); 
}

    /* IDENTIFIERS */
{ID} { 
    /* NOTE: In your Sample Output, 'main' is an Identifier, 
       so it will be caught here, not as a keyword. */
    printf("Identifier: %s\n", yytext); 
    add_to_symbol_table(yytext);
}

    /* CONSTANTS (Numbers and Chars) */
{NUMBER} { 
    printf("Constant: %s\n", yytext); 
}

{CHAR_CONST} { 
    printf("Constant: %s\n", yytext); 
}

\".*\" { 
    printf("String: %s\n", yytext); 
}

    /* ERROR HANDLING: 7H case */
{DIGIT}+({LETTER}|_)+ { 
    printf("\nLEXICAL ERRORS\n");
    printf("Line %d : %s invalid lexeme\n", line_no, yytext);
}

. { 
    printf("LEXICAL ERROR: Unknown character %s at line %d\n", yytext, line_no); 
}

%%

int yywrap() {
    return 1;
}

int main(int argc, char **argv) {
    /* To read from file: ./a.out < input.c */
    
    printf("TOKENS\n");
    yylex();

    printf("\nSYMBOL TABLE ENTRIES\n");
    for(int i = 0; i < sym_count; i++) {
        printf("%d) %s\n", i+1, symbol_table[i]);
    }

    return 0;
}