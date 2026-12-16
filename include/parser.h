#ifndef PARSER_H
#define PARSER_H

ASTNode* parse_primary();

ASTNode* parse_expression();

ASTNode* parse_statement();

ASTNode* parse_function();

ASTNode* parse_program();

#endif
