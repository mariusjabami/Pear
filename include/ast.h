#ifndef AST_H
#define AST_H

typedef enum {
    AST_PROGRAM,
    AST_IF,
AST_WHILE,
AST_FOR,
AST_UNARY,
AST_ASSIGN,
AST_INC_DEC,
    AST_IMPORT,
    AST_DEFINE,
    AST_FUNC_DEF,
    AST_VAR_DECL,
    AST_RETURN,
    AST_BINARY,
    AST_LITERAL,
    AST_CALL,
    AST_IDENT,
    AST_PUFF,
    AST_STRING
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    char name[256];
    char var_type[256];
    int value;
    char op;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* body;
    struct ASTNode* next;
} ASTNode;

ASTNode* ast_new(ASTNodeType type);
void ast_free(ASTNode* node);

#endif
