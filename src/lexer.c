#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

char* source;
int pos;
int line;
Token current;

void advance(){
    current = next_token();
}

void lexer_init(char *src){
    source = src;
    pos = 0;
    line = 1;
}

void skip_whitespace(){
    while(source[pos] == ' ' || source[pos] == '\r' || source[pos] == '\n' || source[pos] == '\t'){
        if(source[pos] == '\n') line++;
        pos++;
    }
}

Token make_token(TokenType type, char *lexeme){
    Token t;
    t.type = type;
    strcpy(t.lexeme, lexeme);
    t.line = line;
    return t;
}

Token next_token(){
    skip_whitespace();

    if(source[pos] == '\0') return make_token(TOKEN_EOF, "EOF");
    char c = source[pos];

    if(c == '-' && source[pos+1] == '>'){
        pos+=2;
        return make_token(TOKEN_ARROW, "->");
    }


    if (c == '+' && source[pos+1] == '+') {
    pos += 2;
    return make_token(TOKEN_INC, "++");
}
if (c == '-' && source[pos+1] == '-') {
    pos += 2;
    return make_token(TOKEN_DEC, "--");
}



    // Símbolos básicos
    if(c == '('){ pos++; return make_token(TOKEN_LPAREN, "("); }
    if(c == ')'){ pos++; return make_token(TOKEN_RPAREN, ")"); }
    if(c == '+'){ pos++; return make_token(TOKEN_PLUS, "+"); }
    if(c == '*'){ pos++; return make_token(TOKEN_MUL, "*"); }
    if(c == '/'){ pos++; return make_token(TOKEN_DIV, "/"); }
    if(c == '-'){ pos++; return make_token(TOKEN_SUB, "-"); }
    if(c == '{'){ pos++; return make_token(TOKEN_LBRACE, "{"); }
    if(c == '}'){ pos++; return make_token(TOKEN_RBRACE, "}"); }
    if(c == ';'){ pos++; return make_token(TOKEN_SEMICOLON, ";"); }
    if(c == '='){ pos++; return make_token(TOKEN_ASSIGN, "=");}
    if(c == '.'){ pos++; return make_token(TOKEN_DOT, ".");}
    if (c == ',') { pos++; return make_token(TOKEN_COMMA, ","); }


    if(c == '"'){
        char buf[256] = {0};
        int i = 0;
        pos++;
        while(source[pos] != '"' || source[pos] == '\0'){
            buf[i++] = source[pos++];
        }
        buf[pos] = '\0';

        if (source[pos] == '"') pos++;  // pula a aspa final
        return make_token(TOKEN_STRING, buf);
    }

if (c == '>') {
    // pode ser >, >=, ou >>
    pos++;
    return make_token(TOKEN_IMPORT, ">");
}
    // indicador de import and define
    if(c == '#'){
       char buf[256];
       int i = 0; 
       pos++;
       while(isalnum(source[pos])){ 
           buf[i++] = source[pos++];
       }

       buf[i] = '\0';

       if(strcmp(buf, "set") == 0) return make_token(TOKEN_DEFINE, buf);

       printf("Erro: use !set or !define insted of %s", buf);    
       return make_token(TOKEN_ERROR, buf);
    }

    // Indicadores e palavras
    if(isalpha(c) || c == '_'){
        char buf[256];
        int i = 0;
        while(isalnum(source[pos])){
            buf[i++] = source[pos++];
        }
        buf[i] = '\0';

        if(strcmp(buf, "f") == 0) return make_token(TOKEN_FN, buf);
        if(strcmp(buf, "none") == 0) return make_token(TOKEN_TYPE, buf);
        if(strcmp(buf, "ret") == 0) return make_token(TOKEN_RETURN, buf);
        if (strcmp(buf, "write") == 0) return make_token(TOKEN_PUFF, buf);
        if (strcmp(buf, "if") == 0) return make_token(TOKEN_IF, buf);
        if (strcmp(buf, "ch") == 0) return make_token(TOKEN_TYPE, buf);
        if (strcmp(buf, "and") == 0) return make_token(TOKEN_AND, buf);
if (strcmp(buf, "or") == 0) return make_token(TOKEN_OR, buf);
if (strcmp(buf, "not") == 0) return make_token(TOKEN_NOT, buf);
if (strcmp(buf, "c") == 0) return make_token(TOKEN_TYPE, buf);
if (strcmp(buf, "else") == 0) return make_token(TOKEN_ELSE, buf);
if (strcmp(buf, "while") == 0) return make_token(TOKEN_WHILE, buf);
if (strcmp(buf, "for") == 0) return make_token(TOKEN_FOR, buf);
if (strcmp(buf, "eq") == 0) return make_token(TOKEN_EQ, buf);
if (strcmp(buf, "neq") == 0) return make_token(TOKEN_NEQ, buf);
if (strcmp(buf, "gt") == 0) return make_token(TOKEN_GT, buf);
if (strcmp(buf, "lt") == 0) return make_token(TOKEN_LT, buf);
if (strcmp(buf, "gte") == 0) return make_token(TOKEN_GTE, buf);
if (strcmp(buf, "lte") == 0) return make_token(TOKEN_LTE, buf);

        if (strcmp(buf, "i8") == 0 || strcmp(buf, "i16") == 0 || 
            strcmp(buf, "i32") == 0 || strcmp(buf, "i64") == 0 ||
            strcmp(buf, "u8") == 0 || strcmp(buf, "u16") == 0 || 
            strcmp(buf, "u32") == 0 || strcmp(buf, "u64") == 0 ||
            strcmp(buf, "void") == 0 || strcmp(buf, "none") == 0) {
            return make_token(TOKEN_TYPE, buf);
        }

        return make_token(TOKEN_IDENT, buf);

    }
    
    // Números
    if(isdigit(c)){ 
        char buf[256];
        int i = 0;
        while(isdigit(source[pos])){
            buf[i++] = source[pos++];
        }
        buf[i] = '\0';
        return make_token(TOKEN_INT, buf);
    }


    char buf[256];
    sprintf(buf, "Caractere %c inesperado %d:%d", c, line, pos);
    pos++;
    return make_token(TOKEN_ERROR, buf);
}
