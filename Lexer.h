#ifndef LEXER_H
#define LEXER_H
#include <stdio.h>


typedef enum {NONE,OP_ALTERNATION, OP_CONCAT, OP_DUPLICATION, LPAREN, RPAREN, CHAR} TokenType;


extern char error[128];
extern int err;



typedef struct
{
    // least precedence to most precedence 
    TokenType type;
    char c; 
} Token;

typedef struct 
{
    const char* regex;
    int pos;
    int eos;
    Token nextTok;
    Token currTok;
}  Lexer;


int LexerInit(Lexer* lexer, const char* str);
int LexerAdvance(Lexer* lexer);
TokenType LexerPeek(Lexer* lexer);
char LexerExpect(Lexer* lexer, TokenType type);

#endif