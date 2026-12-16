#ifndef SYMBOL_H
#define SYMBOL_H

typedef struct Symbol {
    char name[256];
    char type[256];
    int is_function;
    struct Symbol* next;
} Symbol;

void init_symbols();
void add_symbol(char* name, char* type, int is_function);
Symbol* find_symbol(char* name);
void free_symbols();

#endif
