#include "ast.h"
#include <stdlib.h>
#include <string.h>

ASTNode* ast_new(ASTNodeType type) {
    ASTNode* node = malloc(sizeof(ASTNode));
    node->type = type;
    node->name[0] = '\0';
    node->var_type[0] = '\0';
    node->value = 0;
    node->op = '\0';
    node->left = NULL;
    node->right = NULL;
    node->body = NULL;
    node->next = NULL;
    return node;
}

void ast_free(ASTNode* node) {
    if (node == NULL) return;
    ast_free(node->left);
    ast_free(node->right);
    ast_free(node->body);
    ast_free(node->next);
    free(node);
}
