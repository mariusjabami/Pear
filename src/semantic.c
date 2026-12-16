#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"
#include "symbol.h"

static void check_node(ASTNode* node);
static int has_main = 0;
static int has_init = 0;
static int has_types = 0;
static char current_func_type[256];
static char current_func_name[256];
static int has_return;
static int loop_depth = 0;

void semantic_analysis(ASTNode* node) {
    if (!node) {
        printf("Erro interno: AST nula\n");
        exit(1);
    }
    init_symbols();
    has_main = 0;
    has_init = 0;
    has_types = 0;
    has_return = 0;
    loop_depth = 0;
    current_func_type[0] = '\0';
    current_func_name[0] = '\0';
    
    check_node(node);
    
    if (!has_main) {
        printf("Erro Pear: programa precisa de uma função 'main'\n");
        exit(1);
    }
    free_symbols();
}

static void check_node(ASTNode* node) {
    if (!node) return;

    switch (node->type) {

        // ==================== PROGRAMA ====================
        case AST_PROGRAM: {
            if (!node->body) {
                printf("Erro Pear: programa vazio\n");
                exit(1);
            }
            ASTNode* item = node->body;
            while (item) {
                check_node(item);
                item = item->next;
            }
            break;
        }

        // ==================== IMPORT ====================
        case AST_IMPORT: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: import sem nome de arquivo\n");
                exit(1);
            }
            if (strcmp(node->name, "init.p") == 0) {
                if (has_init) {
                    printf("Erro Pear: 'init.p' já importado\n");
                    exit(1);
                }
                has_init = 1;
            } else if (strcmp(node->name, "types.p") == 0) {
                if (has_types) {
                    printf("Erro Pear: 'types.p' já importado\n");
                    exit(1);
                }
                has_types = 1;
            } else {
                printf("Erro Pear: arquivo '%s' não encontrado\n", node->name);
                exit(1);
            }
            break;
        }

        // ==================== DEFINE ====================
        case AST_DEFINE: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: #set sem nome\n");
                exit(1);
            }
            if (find_symbol(node->name)) {
                printf("Erro Pear: '#set %s' já definido\n", node->name);
                exit(1);
            }
            if (!node->left) {
                printf("Erro Pear: '#set %s' sem valor\n", node->name);
                exit(1);
            }
            add_symbol(node->name, "define", 2);
            check_node(node->left);
            break;
        }

        // ==================== FUNÇÃO ====================
        case AST_FUNC_DEF: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: função sem nome\n");
                exit(1);
            }
            if (find_symbol(node->name)) {
                printf("Erro Pear: função '%s' já declarada\n", node->name);
                exit(1);
            }
            if (!node->var_type || node->var_type[0] == '\0') {
                printf("Erro Pear: função '%s' sem tipo de retorno\n", node->name);
                exit(1);
            }
            
            add_symbol(node->name, node->var_type, 1);

            strcpy(current_func_name, node->name);
            strcpy(current_func_type, node->var_type);
            has_return = 0;

            if (strcmp(node->name, "main") == 0) {
                has_main = 1;
                if (strcmp(node->var_type, "void") != 0 && 
                    strcmp(node->var_type, "none") != 0 &&
                    strcmp(node->var_type, "i32") != 0 &&
                    strcmp(node->var_type, "i64") != 0) {
                    printf("Erro Pear: 'main' deve retornar i32, i64, void ou none, não '%s'\n", 
                           node->var_type);
                    exit(1);
                }
            }

            if (!node->body) {
                printf("Erro Pear: função '%s' tem corpo vazio\n", node->name);
                exit(1);
            }

            ASTNode* stmt = node->body;
            while (stmt) {
                check_node(stmt);
                stmt = stmt->next;
            }

            if (!has_return && 
                strcmp(current_func_type, "void") != 0 &&
                strcmp(current_func_type, "none") != 0) {
                printf("Erro Pear: função '%s' retorna '%s' mas não tem 'ret'\n", 
                       current_func_name, current_func_type);
                exit(1);
            }

            break;
        }

        // ==================== VARIÁVEL ====================
        case AST_VAR_DECL: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: declaração sem nome de variável\n");
                exit(1);
            }
            if (!node->var_type || node->var_type[0] == '\0') {
                printf("Erro Pear: variável '%s' sem tipo\n", node->name);
                exit(1);
            }
            if (find_symbol(node->name)) {
                printf("Erro Pear: variável '%s' já declarada\n", node->name);
                exit(1);
            }
            
            add_symbol(node->name, node->var_type, 0);
            if (node->left) check_node(node->left);
            break;
        }

        // ==================== IDENTIFICADOR ====================
        case AST_IDENT: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: identificador vazio\n");
                exit(1);
            }
            Symbol* s = find_symbol(node->name);
            if (!s) {
                printf("Erro Pear: '%s' não declarado\n", node->name);
                exit(1);
            }
            if (s->is_function == 1) {
                printf("Erro Pear: '%s' é uma função, não pode ser usada como variável\n", 
                       node->name);
                exit(1);
            }
            break;
        }

        // ==================== ATRIBUIÇÃO ====================
        case AST_ASSIGN: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: atribuição sem nome\n");
                exit(1);
            }
            Symbol* s = find_symbol(node->name);
            if (!s) {
                printf("Erro Pear: '%s' não declarado, não pode atribuir\n", node->name);
                exit(1);
            }
            if (s->is_function == 1) {
                printf("Erro Pear: não pode atribuir a função '%s'\n", node->name);
                exit(1);
            }
            if (node->left) check_node(node->left);
            break;
        }

        // ==================== CHAMADA DE FUNÇÃO ====================
        case AST_CALL: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: chamada de função sem nome\n");
                exit(1);
            }
            Symbol* s = find_symbol(node->name);
            if (!s) {
                printf("Erro Pear: função '%s' não declarada\n", node->name);
                exit(1);
            }
            if (!s->is_function) {
                printf("Erro Pear: '%s' não é uma função\n", node->name);
                exit(1);
            }
            break;
        }

        // ==================== WRITE (PUFF) ====================
        case AST_PUFF: {
            if (!has_init) {
                printf("Erro Pear: 'write' precisa de '> \"init.p\"'\n");
                exit(1);
            }
            if (!node->left) {
                printf("Erro Pear: 'write' sem argumentos\n");
                exit(1);
            }
            // Verifica primeiro argumento (formato) e restantes
            check_node(node->left);
            ASTNode* arg = node->left->next;
            while (arg) {
                check_node(arg);
                arg = arg->next;
            }
            break;
        }

        // ==================== RETURN ====================
        case AST_RETURN: {
            if (current_func_name[0] == '\0') {
                printf("Erro Pear: 'ret' fora de função\n");
                exit(1);
            }
            
            has_return = 1;

            if (node->left && 
                (strcmp(current_func_type, "void") == 0 ||
                 strcmp(current_func_type, "none") == 0)) {
                printf("Erro Pear: função '%s' é '%s', não pode retornar valor\n",
                       current_func_name, current_func_type);
                exit(1);
            }

            if (!node->left && 
                strcmp(current_func_type, "void") != 0 &&
                strcmp(current_func_type, "none") != 0) {
                printf("Erro Pear: função '%s' retorna '%s', 'ret' precisa de um valor\n",
                       current_func_name, current_func_type);
                exit(1);
            }

            if (node->left) check_node(node->left);
            break;
        }

        // ==================== IF ====================
        case AST_IF: {
            if (!node->left) {
                printf("Erro Pear: 'if' sem condição\n");
                exit(1);
            }
            check_node(node->left);
            
            if (!node->body) {
                printf("Erro Pear: 'if' sem corpo\n");
                exit(1);
            }
            
            ASTNode* stmt = node->body;
            while (stmt) {
                check_node(stmt);
                stmt = stmt->next;
            }
            
            if (node->right) check_node(node->right);
            break;
        }

        // ==================== WHILE ====================
        case AST_WHILE: {
            if (!node->left) {
                printf("Erro Pear: 'while' sem condição\n");
                exit(1);
            }
            check_node(node->left);
            
            if (!node->body) {
                printf("Erro Pear: 'while' sem corpo\n");
                exit(1);
            }
            
            loop_depth++;
            ASTNode* stmt = node->body;
            while (stmt) {
                check_node(stmt);
                stmt = stmt->next;
            }
            loop_depth--;
            break;
        }

        // ==================== FOR ====================
        case AST_FOR: {
            if (!node->body) {
                printf("Erro Pear: 'for' sem corpo\n");
                exit(1);
            }
            
            if (node->left) check_node(node->left);
            if (node->right) check_node(node->right);
            
            loop_depth++;
            ASTNode* stmt = node->body;
            while (stmt) {
                check_node(stmt);
                stmt = stmt->next;
            }
            loop_depth--;
            break;
        }

        // ==================== BINARY ====================
        case AST_BINARY: {
            if (!node->left || !node->right) {
                printf("Erro Pear: operação binária incompleta\n");
                exit(1);
            }
            check_node(node->left);
            check_node(node->right);

            // Divisão por zero literal
            if (node->op == '/' && 
                node->right->type == AST_LITERAL && 
                node->right->value == 0) {
                printf("Erro Pear: divisão por zero\n");
                exit(1);
            }

            // Operações com strings
            if (node->left->type == AST_STRING || node->right->type == AST_STRING) {
                if (node->op != '+') {
                    printf("Erro Pear: strings só podem ser concatenadas com '+'\n");
                    exit(1);
                }
            }
            break;
        }

        // ==================== UNARY ====================
        case AST_UNARY: {
            if (!node->left) {
                printf("Erro Pear: operador unário sem operando\n");
                exit(1);
            }
            check_node(node->left);
            break;
        }

        // ==================== INC/DEC ====================
        case AST_INC_DEC: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: operador ++/-- sem variável\n");
                exit(1);
            }
            Symbol* s = find_symbol(node->name);
            if (!s) {
                printf("Erro Pear: '%s' não declarado para ++/--\n", node->name);
                exit(1);
            }
            if (s->is_function) {
                printf("Erro Pear: não pode usar ++/-- em função '%s'\n", node->name);
                exit(1);
            }
            break;
        }

        // ==================== LITERAL ====================
        case AST_LITERAL:
            break;

        // ==================== STRING ====================
        case AST_STRING: {
            if (!node->name || node->name[0] == '\0') {
                printf("Erro Pear: string vazia\n");
                exit(1);
            }
            break;
        }

        // ==================== DESCONHECIDO ====================
        default: {
            printf("Erro interno: tipo de nó desconhecido %d\n", node->type);
            exit(1);
        }
    }
}
