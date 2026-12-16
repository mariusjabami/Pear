#ifndef LEXER_H
#define LEXER_H

extern char* source;
extern int line;
extern int pos;

void advance();

typedef enum {
    TOKEN_FN,
    TOKEN_IMPORT,
    TOKEN_IF,
TOKEN_ELSE,
TOKEN_WHILE,
TOKEN_FOR,
TOKEN_EQ,
TOKEN_NEQ,
TOKEN_GT,
TOKEN_LT,
TOKEN_GTE,
TOKEN_LTE,
TOKEN_COMMA,
TOKEN_INC,   // ++
TOKEN_DEC,   // --
             TOKEN_AND,
             TOKEN_NOT,
             TOKEN_OR,
    TOKEN_DEFINE,
    TOKEN_DOT,
    TOKEN_IDENT,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_PLUS,
    TOKEN_MUL,
    TOKEN_DIV,
    TOKEN_SUB,
    TOKEN_ASSIGN,
    TOKEN_ARROW,
    TOKEN_SEMICOLON,
    TOKEN_INT,
    TOKEN_TYPE,
    TOKEN_RETURN,
    TOKEN_ERROR,
    TOKEN_PUFF,
    TOKEN_STRING,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char lexeme[256];
    int line;
} Token;

void lexer_init(char *src);
void skip_whitespace();
Token make_token(TokenType type, char *lexeme);
Token next_token();


extern Token current;
#endif
