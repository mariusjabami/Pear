#include <stdio.h>
#include "codegen.h"
#include <stdlib.h>
#include <string.h>


static FILE* out;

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
        // if normal
        fprintf(out, "    if (");
        gen_node(node->left);
        fprintf(out, ") {\n");
    } else {
        // else (sem condição)
        fprintf(out, "    else {\n");
    }
    
    {
        ASTNode* stmt = node->body;
        while (stmt) {
            gen_node(stmt);
            stmt = stmt->next;
        }
    }
    
    fprintf(out, "    }\n");
    
    // else / else if
    if (node->right) {
        gen_node(node->right);
    }
    break;
        case AST_IMPORT:
            if(strcmp(node->name, "init.p") == 0){

                fprintf(out, "#include <stdio.h>\n");

            } else if(strcmp(node->name, "types.p") == 0){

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
            fprintf(out ,"#define %s %d", node->name, node->left->value);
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
            gen_node(stmt);
            stmt = stmt->next;
        }
    }
    fprintf(out, "    }\n");
    break;
    case AST_FOR:

    fprintf(out, "    for (");
    gen_node(node->left);               // i32 i = 0
    fprintf(out, " ");
    gen_node(node->right);              // i < 10
    fprintf(out, "; ");
    gen_node(node->body);               // i = i + 1 (primeiro statement)
    fprintf(out, ") {\n");
    {
        ASTNode* stmt = node->body->next;  // resto do corpo
        while (stmt) {
            gen_node(stmt);
            stmt = stmt->next;
        }
    }
    fprintf(out, "    }\n");
    break;
case AST_BINARY:
    gen_node(node->left);
    switch (node->op) {
        case '>': fprintf(out, " > "); break;
        case '<': fprintf(out, " < "); break;
        case '=': fprintf(out, " == "); break;
        case '!': fprintf(out, " != "); break;
        case 'G': fprintf(out, " >= "); break;
        case 'L': fprintf(out, " <= "); break;
        default: fprintf(out, " %c ", node->op); break;
    }
    gen_node(node->right);
    break;
        case AST_FUNC_DEF:
            fprintf(out, "%s %s() {\n", node->var_type, node->name);
            ASTNode* stmt = node->body;
            while (stmt) {
                    gen_node(stmt);
                    stmt = stmt->next;
                }
            fprintf(out, "}\n");
            break;

            case AST_PUFF: {
    fprintf(out, "    printf(");
    
    // A string de formato está em node->left (AST_STRING)
    // Converte "Ola {} e {}" para "Ola %d e %d"
    char* fmt = node->left->name;
    fprintf(out, "\"");
    for (int i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] == '{' && fmt[i+1] == '}') {
            fprintf(out, "%%d");
            i++;  // pula o '}'
        } else {
            fprintf(out, "%c", fmt[i]);
        }
    }
    fprintf(out, "\"");
    
    // Argumentos extra
    ASTNode* arg = node->left->next;
    while (arg) {
        fprintf(out, ", ");
        gen_node(arg);
        arg = arg->next;
    }
    
    fprintf(out, ");\n");
    break;
}

case 'I': fprintf(out, "%s++", node->left->name); break;
case 'D': fprintf(out, "%s--", node->left->name); break;
        case AST_RETURN:
            if(!node->left){
                fprintf(out, "    return;\n");
            } else {
                fprintf(out, "    return ");
                gen_node(node->left);
                fprintf(out, ";\n");
            } 
            break;

        case AST_PROGRAM:
            {
                ASTNode* func = node->body;
                while (func) {
                    gen_node(func);
                    fprintf(out, "\n");
                    func = func->next;
                }
            }
            break;

        case AST_VAR_DECL:
            if(node->left){
                if(node->left->var_type){
                    fprintf(out, "%s %s = ", node->var_type, node->name);
                    gen_node(node->left);
                    fprintf(out, ";\n");
                } else {
                    fprintf(out, "   %s = ", node->name);
                    gen_node(node->left);
                    fprintf(out, ";\n");
                }
            } else {
                fprintf(out, "    %s %s", node->var_type, node->name);
                fprintf(out, ";\n");
            }

            break;

            case AST_INC_DEC:
            if(node->op  == 'I'){
               fprintf(out, " %s++", node->name); 
            }
            else if(node->op  == 'D'){
               fprintf(out, " %s--", node->name); 
            }
 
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

