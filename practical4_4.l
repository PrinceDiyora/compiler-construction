%option noyywrap

%{
#include <stdio.h>

int lowerC=0, upperC=0, digitC=0, symC=0, bad=0;
int len=0;
%}

%%
[a-z]       { lowerC++; len++; }
[A-Z]       { upperC++; len++; }
[0-9]       { digitC++; len++; }
[*;#$@]     { symC++;  len++; }
\n          {
                if (!bad && len >= 9 && len <= 15 &&
                    lowerC >= 1 && upperC >= 1 && digitC >= 1 && symC >= 1)
                    printf("Valid password\n");
                else
                    printf("Invalid password\n");
                return 0;
            }
.           { bad = 1; len++; }   /* any other character makes it invalid */
%%

int main(void) {
    yylex();
    return 0;
}
