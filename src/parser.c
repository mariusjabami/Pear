#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lexer.h"
#include "ast.h"
#include "parser.h"

void expect(TokenType type){
    if(current.type != type){
        printf("Erro na linha %d: esperava %d encontrou '%s'\n", current.line, type, current.lexeme);
        exit(1);
    }
    advance();
}

ASTNode* parse_primary() {

    if (current.type == TOKEN_NOT) {
        ASTNode* node = ast_new(AST_UNARY);
        node->op = '!';
        advance();
        node->left = parse_primary();
        return node;
    }

    if (current.type == TOKEN_STRING) {
        ASTNode* node = ast_new(AST_STRING);
        strcpy(node->name, current.lexeme);
        advance();
        return node;
    }

    if(current.type == TOKEN_INT){
        ASTNode* node = ast_new(AST_LITERAL);
        node->value = atoi(current.lexeme);
        advance();
        return node;
    }

    if(current.type == TOKEN_IDENT){
        ASTNode* node = ast_new(AST_IDENT); 
        strcpy(node->name, current.lexeme);
        advance();
        return node;
    }
printf("Erro na linha %d: esperava número ou identificador, encontrou '%s'\n", current.line, current.lexeme);
    exit(1);
}

ASTNode* parse_expression() {
    ASTNode* left = parse_primary();

    // Multiplicação e divisão
    if(current.type == TOKEN_MUL){
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '*';
        node->left = left;
        advance();
        node->right = parse_primary(); 
        return node;
    }

    if(current.type == TOKEN_DIV){
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '/';
        node->left = left;
        advance();
        node->right = parse_primary(); 
        return node;
    }

    // Soma e subtração
    if(current.type == TOKEN_PLUS){
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '+';
        node->left = left;
        advance();
        node->right = parse_primary(); 
        return node;
    }

    if(current.type == TOKEN_SUB){
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '-';
        node->left = left;
        advance();
        node->right = parse_primary(); 
        return node;
    }

    // Comparações
    if (current.type == TOKEN_GT) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '>';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    if (current.type == TOKEN_LT) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '<';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    if (current.type == TOKEN_EQ) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '=';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    if (current.type == TOKEN_NEQ) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '!';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    if (current.type == TOKEN_GTE) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = 'G';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    if (current.type == TOKEN_LTE) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = 'L';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    // Lógicos
    if (current.type == TOKEN_AND) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '&';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    if (current.type == TOKEN_OR) {
        ASTNode* node = ast_new(AST_BINARY);
        node->op = '|';
        node->left = left;
        advance();
        node->right = parse_primary();
        return node;
    }

    return left;
}

ASTNode* parse_statement() {

    // ===== WHILE =====
    if (current.type == TOKEN_WHILE) {
        ASTNode* node = ast_new(AST_WHILE);
        advance();
        expect(TOKEN_LPAREN);
        node->left = parse_expression();
        expect(TOKEN_RPAREN);
        expect(TOKEN_LBRACE);
        
        ASTNode* anterior = NULL;
        while (current.type != TOKEN_RBRACE) {
            ASTNode* stmt = parse_statement();
            if (anterior == NULL) {
                node->body = stmt;
            } else {
                anterior->next = stmt;
            }
            anterior = stmt;
        }
        expect(TOKEN_RBRACE);
        return node;
    }

    // ===== FOR =====
    if (current.type == TOKEN_FOR) {
        ASTNode* node = ast_new(AST_FOR);
        advance();
        expect(TOKEN_LPAREN);
        
        if (current.type != TOKEN_SEMICOLON) {
            node->left = parse_statement();
        }

        if (current.type != TOKEN_SEMICOLON) {
            node->right = parse_expression();
        }

        expect(TOKEN_SEMICOLON);
        
        // incremento (opcional) - não usa parse_statement para evitar o ';'
if (current.type != TOKEN_RPAREN) {
    if (current.type == TOKEN_IDENT) {
        char nome[256];
        strcpy(nome, current.lexeme);
        advance();
        
        if (current.type == TOKEN_ASSIGN) {
            ASTNode* assign = ast_new(AST_ASSIGN);
            strcpy(assign->name, nome);
            advance();
            assign->left = parse_expression();
            node->body = assign;  // primeiro item do corpo é o incremento
        }
        // ++ e -- no incremento
        else if (current.type == TOKEN_INC) {
            ASTNode* inc = ast_new(AST_INC_DEC);
            inc->op = 'I';
            strcpy(inc->name, nome);
            expect(TOKEN_INC);
            node->body = inc;
        }
        else if (current.type == TOKEN_DEC) {
            ASTNode* dec = ast_new(AST_INC_DEC);
            dec->op = 'D';
            strcpy(dec->name, nome);
            expect(TOKEN_DEC);
            node->body = dec;
        }
    }
}
        
        expect(TOKEN_RPAREN);
        expect(TOKEN_LBRACE);
        
        ASTNode* anterior = NULL;
        while (current.type != TOKEN_RBRACE) {
            ASTNode* stmt = parse_statement();
            if (anterior == NULL) {
                if (node->body) {
                    ASTNode* temp = node->body;
                    while (temp->next) temp = temp->next;
                    temp->next = stmt;
                } else {
                    node->body = stmt;
                }
            } else {
                anterior->next = stmt;
            }
            anterior = stmt;
        }
        expect(TOKEN_RBRACE);
        return node;
    }

    // ===== IF =====
    if (current.type == TOKEN_IF) {
        ASTNode* node = ast_new(AST_IF);
        advance();
        expect(TOKEN_LPAREN);
        node->left = parse_expression();
        expect(TOKEN_RPAREN);
        expect(TOKEN_LBRACE);
        
        ASTNode* anterior = NULL;
        while (current.type != TOKEN_RBRACE) {
            ASTNode* stmt = parse_statement();
            if (anterior == NULL) {
                node->body = stmt;
            } else {
                anterior->next = stmt;
            }
            anterior = stmt;
        }
        expect(TOKEN_RBRACE);
        
        if (current.type == TOKEN_ELSE) {
            advance();
            
            if (current.type == TOKEN_IF) {
                node->right = parse_statement();
            } else if (current.type == TOKEN_LBRACE) {
                ASTNode* else_node = ast_new(AST_IF);
                else_node->left = NULL;
                advance();
                
                ASTNode* ant = NULL;
                while (current.type != TOKEN_RBRACE) {
                    ASTNode* stmt = parse_statement();
                    if (ant == NULL) {
                        else_node->body = stmt;
                    } else {
                        ant->next = stmt;
                    }
                    ant = stmt;
                }
                expect(TOKEN_RBRACE);
                node->right = else_node;
            } else {
                printf("Erro: esperava '{' ou 'if' depois de 'else'\n");
                exit(1);
            }
        }
        return node;
    }

    // ===== IMPORT =====
    if (current.type == TOKEN_IMPORT) {
        ASTNode* node = ast_new(AST_IMPORT);
        advance();
        strcpy(node->name, current.lexeme);
        expect(TOKEN_STRING);
        return node;
    }

    // ===== DEFINE =====
    if (current.type == TOKEN_DEFINE) {
        ASTNode* node = ast_new(AST_DEFINE);
        advance();
        strcpy(node->name, current.lexeme);
        expect(TOKEN_IDENT);
        node->left = parse_expression();
        return node;
    }

    // ===== WRITE =====
    if (current.type == TOKEN_PUFF) {
        ASTNode* node = ast_new(AST_PUFF);
        advance();
        expect(TOKEN_LPAREN);
        node->left = parse_expression();
        
        ASTNode* ultimo = node->left;
        while (current.type == TOKEN_COMMA) {
            advance();
            ASTNode* arg = parse_expression();
            ultimo->next = arg;
            ultimo = arg;
        }
        
        expect(TOKEN_RPAREN);
        expect(TOKEN_SEMICOLON);
        return node;
    }

    // ===== IDENT (chamada, atribuição, ++, --) =====
    if(current.type == TOKEN_IDENT){
        char nome[256];
        strcpy(nome, current.lexeme);
        advance();

        // ++
        if(current.type == TOKEN_INC){
            ASTNode* node = ast_new(AST_INC_DEC);
            node->op = 'I';
            strcpy(node->name, nome);
            expect(TOKEN_INC);
            expect(TOKEN_SEMICOLON);
            return node;
        }

        // --
        if(current.type == TOKEN_DEC){
            ASTNode* node = ast_new(AST_INC_DEC);
            node->op = 'D';
            strcpy(node->name, nome);
            expect(TOKEN_INC);
            expect(TOKEN_SEMICOLON);
            return node;
        }

        // chamada de função
        if(current.type == TOKEN_LPAREN){
            ASTNode* node = ast_new(AST_CALL);
            strcpy(node->name, nome);
            advance();
            expect(TOKEN_RPAREN);
            expect(TOKEN_SEMICOLON); 
            return node;
        }

        // atribuição
        if(current.type == TOKEN_ASSIGN){
            ASTNode* node = ast_new(AST_ASSIGN);
            strcpy(node->name, nome);
            advance(); 
            node->left = parse_expression();
            expect(TOKEN_SEMICOLON);
            return node;
        }

        printf("Erro na linha %d: token inesperado depois de '%s'\n", current.line, nome);
        exit(1);
    }

    // ===== TYPE (declaração de variável) =====
    if(current.type == TOKEN_TYPE){
        ASTNode* node = ast_new(AST_VAR_DECL);
        strcpy(node->var_type, current.lexeme);
        advance();
        strcpy(node->name, current.lexeme);
        advance();

        if(current.type == TOKEN_ASSIGN){
            advance();
            node->left = parse_expression();
        } else {
            node->left = NULL;
        }
        expect(TOKEN_SEMICOLON); 
        return node;
    }
        
    // ===== RETURN =====
    if(current.type == TOKEN_RETURN){ 
        ASTNode* node = ast_new(AST_RETURN);
        advance();
        if (current.type == TOKEN_SEMICOLON) {
            node->left = NULL;
            advance();
            return node;
        }
        node->left = parse_expression();
        expect(TOKEN_SEMICOLON);
        return node;
    }

    printf("Erro na linha %d: esperava declaração ou return\n", current.line);
    exit(1);
}

ASTNode* parse_program() {
    int flag = 0;
    ASTNode* program = ast_new(AST_PROGRAM);
    ASTNode* ultimo = NULL;

    while (current.type != TOKEN_EOF) {
        ASTNode* func = parse_function();
        
        if(func->type == AST_FUNC_DEF && strcmp(func->name, "main") == 0){
            flag = 1;
        }

        if (ultimo == NULL) {
            program->body = func;
        } else {
            ultimo->next = func;
        }
        ultimo = func;
    }

    if(flag){
        return program;
    }
    printf("Erro: precisa de uma função 'main'!\n");
    exit(1);
}

ASTNode* parse_function() {

    if(current.type == TOKEN_IMPORT){
        ASTNode* node = parse_statement();
        return node;
    }

    if(current.type == TOKEN_DEFINE){
        ASTNode* node = parse_statement();
        return node;
    }

    if(current.type == TOKEN_TYPE){
        ASTNode* node = parse_statement(); 
        return node;
    }

    expect(TOKEN_FN);
    ASTNode* node = ast_new(AST_FUNC_DEF);
    strcpy(node->name, current.lexeme);
    advance();
    expect(TOKEN_LPAREN);
    expect(TOKEN_RPAREN);

    expect(TOKEN_ARROW);
    strcpy(node->var_type, current.lexeme);
    advance();

    expect(TOKEN_LBRACE);
    
    ASTNode* anterior = NULL;

    while(current.type != TOKEN_RBRACE){
        ASTNode* stmt = parse_statement();

        if(anterior == NULL){
            node->body = stmt;
        } else {
            anterior->next = stmt;
        }

        anterior = stmt;
    }

    expect(TOKEN_RBRACE);
    return node;
}
