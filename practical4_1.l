%option noyywrap
%{
#include <stdio.h>
%}

%%
[0-9]+        { printf("%s\n", yytext); }   /* extract numbers */
[ \t\n]+     ;                            /* ignore whitespace */

.            ;                            /* ignore symbols */
%%

int main() {
    yylex();
    return 0;
}

