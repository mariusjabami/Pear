#include <stdio.h>
#include "codegen.h"
#include <stdlib.h>
#include <string.h>

static FILE* out;

// Forward declaration — gen_node chama gen_stmt e vice-versa
static void gen_node(ASTNode* node);

// Helper: gera um statement e garante o terminador correto.
// - ASSIGN / INC_DEC: o nó imprime só a expressão, o helper mete ";\n"
// - VAR_DECL: o nó imprime o ";" mas não o "\n" (para o init do for não
//   ficar com newline no meio); o helper mete só o "\n"
// - Restantes: o nó já imprime tudo o que precisa
static void gen_stmt(ASTNode* node) {
    if (!node) return;
    gen_node(node);
    if (node->type == AST_ASSIGN || node->type == AST_INC_DEC) {
        fprintf(out, ";\n");
    } else if (node->type == AST_VAR_DECL) {
        fprintf(out, "\n");
    }
}

static void gen_node(ASTNode* node) {
    if (!node) return;

    switch (node->type) {
        case '&': fprintf(out, " && "); break;
        case '|': fprintf(out, " || "); break;

        case AST_UNARY:
            if (node->op == '!') {
                fprintf(out, "!(");
                gen_node(node->left);
                fprintf(out, ")");
            }
            break;

        case AST_IF:
            if (node->left) {
                fprintf(out, "    if (");
                gen_node(node->left);
                fprintf(out, ") {\n");
            } else {
                fprintf(out, "    else {\n");
            }
            {
                ASTNode* stmt = node->body;
                while (stmt) {
                    gen_stmt(stmt);
                    stmt = stmt->next;
                }
            }
            fprintf(out, "    }\n");

            if (node->right) {
                gen_node(node->right);
            }
            break;

        case AST_IMPORT:
            if (strcmp(node->name, "init.p") == 0) {
                fprintf(out, "#include <stdio.h>\n");
            } else if (strcmp(node->name, "types.p") == 0) {
                fprintf(out, "#include <stdint.h>\n");
                fprintf(out, "typedef int8_t   i8;\n");
                fprintf(out, "typedef int16_t  i16;\n");
                fprintf(out, "typedef int64_t  i64;\n");
                fprintf(out, "typedef uint8_t  u8;\n");
                fprintf(out, "typedef uint16_t u16;\n");
                fprintf(out, "typedef uint32_t u32;\n");
                fprintf(out, "typedef uint64_t u64;\n");
                fprintf(out, "typedef void     none;\n\n");
            }
            break;

        case AST_DEFINE:
            fprintf(out, "#define %s %d\n", node->name, node->left->value);
            break;

        case AST_CALL:
            fprintf(out, "    %s();\n", node->name);
            break;

        case AST_LITERAL:
            fprintf(out, "%d", node->value);
            break;

        case AST_IDENT:
            fprintf(out, "%s", node->name);
            break;

        case AST_STRING:
            fprintf(out, "\"%s\"", node->name);
            break;

        case AST_WHILE:
            fprintf(out, "    while (");
            gen_node(node->left);
            fprintf(out, ") {\n");
            {
                ASTNode* stmt = node->body;
                while (stmt) {
                    gen_stmt(stmt);
                    stmt = stmt->next;
                }
            }
            fprintf(out, "    }\n");
            break;

        case AST_FOR:
            fprintf(out, "    for (");
            gen_node(node->left);              // VAR_DECL → "i32 i = 0;" (1º ;)
            fprintf(out, " ");
            gen_node(node->right);             // condição
            fprintf(out, "; ");                // 2º ;
            gen_node(node->body);              // incremento — SEM ';' (vem do ')')
            fprintf(out, ") {\n");
            {
                ASTNode* stmt = node->body->next;
                while (stmt) {
                    gen_stmt(stmt);            // corpo — COM ';' e '\n'
                    stmt = stmt->next;
                }
            }
            fprintf(out, "    }\n");
            break;

        case AST_BINARY:
            gen_node(node->left);
            switch (node->op) {
                case '>': fprintf(out, " > ");  break;
                case '<': fprintf(out, " < ");  break;
                case '=': fprintf(out, " == "); break;
                case '!': fprintf(out, " != "); break;
                case 'G': fprintf(out, " >= "); break;
                case 'L': fprintf(out, " <= "); break;
                default:  fprintf(out, " %c ", node->op); break;
            }
            gen_node(node->right);
            break;

        case AST_FUNC_DEF: {
            fprintf(out, "%s %s() {\n", node->var_type, node->name);
            ASTNode* stmt = node->body;
            while (stmt) {
                gen_stmt(stmt);
                stmt = stmt->next;
            }
            fprintf(out, "}\n");
            break;
        }

        case AST_PUFF: {
            fprintf(out, "    printf(");

            char* fmt = node->left->name;
            fprintf(out, "\"");
            for (int i = 0; fmt[i] != '\0'; i++) {
                if (fmt[i] == '{' && fmt[i+1] == '}') {
                    fprintf(out, "%%d");
                    i++;
                } else {
                    fprintf(out, "%c", fmt[i]);
                }
            }
            fprintf(out, "\"");

            ASTNode* arg = node->left->next;
            while (arg) {
                fprintf(out, ", ");
                gen_node(arg);
                arg = arg->next;
            }

            fprintf(out, ");\n");
            break;
        }

        case AST_RETURN:
            if (!node->left) {
                fprintf(out, "    return;\n");
            } else {
                fprintf(out, "    return ");
                gen_node(node->left);
                fprintf(out, ";\n");
            }
            break;

        case AST_PROGRAM: {
            ASTNode* func = node->body;
            while (func) {
                gen_node(func);
                fprintf(out, "\n");
                func = func->next;
            }
            break;
        }

        case AST_VAR_DECL:
            if (node->left) {
                if (node->left->var_type) {
                    fprintf(out, "%s %s = ", node->var_type, node->name);
                    gen_node(node->left);
                    fprintf(out, ";");          // sem \n — gen_stmt mete
                } else {
                    fprintf(out, "   %s = ", node->name);
                    gen_node(node->left);
                    fprintf(out, ";");          // sem \n
                }
            } else {
                fprintf(out, "    %s %s", node->var_type, node->name);
                fprintf(out, ";");              // sem \n
            }
            break;

        case AST_INC_DEC:
            if (node->op == 'I')      fprintf(out, "%s++", node->name);
            else if (node->op == 'D') fprintf(out, "%s--", node->name);
            break;

        case AST_ASSIGN:
            fprintf(out, "%s = ", node->name);
            gen_node(node->left);
            break;

        default:
            break;
    }
}

void codegen(ASTNode* node, const char* output_path) {
    out = fopen(output_path, "w");
    if (!out) {
        perror("Erro ao criar ficheiro");
        return;
    }

    fprintf(out, "#include <stdint.h>\n");
    fprintf(out, "typedef int32_t  i32;\n");
    fprintf(out, "typedef char ch;\n");
    fprintf(out, "typedef char c;\n");

    gen_node(node);
    fclose(out);

    char comando[512];
    sprintf(comando, "gcc %s -o teste", output_path);
    system(comando);

    printf("Executável gerado: teste\n");
}
