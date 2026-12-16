#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "ast.h"
#include "parser.h"
#include "codegen.h"
#include "semantic.h"

FILE* f;

char* read_f(const char* in_path){
    f = fopen(in_path, "r");

    fseek(f, 0, SEEK_END);
    long t = ftell(f);
    rewind(f);

    char* buf = malloc(t + 1);
    fread(buf, 1, t, f);
    buf[t] = '\0';
    fclose(f);

    return buf;
    
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Uso: pear <arquivo.pear>\n");
        return 1;
    }

    char* src = read_f(argv[1]);

    lexer_init(src);
    advance();

    ASTNode* ast = parse_program();
    printf("DEBUG: parse_program terminou, ast->type = %d\n", ast->type);
semantic_analysis(ast);
    codegen(ast, "output.c");

    free(src);
    ast_free(ast);
    return 0;
}
