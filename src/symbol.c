#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol.h"

static Symbol* table = NULL;

void init_symbols() {
    table = NULL;
}

void add_symbol(char* name, char* type, int is_function) {
    Symbol* s = malloc(sizeof(Symbol));
    strcpy(s->name, name);
    strcpy(s->type, type);
    s->is_function = is_function;
    s->next = table;
    table = s;
}

Symbol* find_symbol(char* name) {
    Symbol* s = table;
    while (s) {
        if (strcmp(s->name, name) == 0) return s;
        s = s->next;
    }
    return NULL;
}

void free_symbols() {
    Symbol* s = table;
    while (s) {
        Symbol* next = s->next;
        free(s);
        s = next;
    }
    table = NULL;
}
