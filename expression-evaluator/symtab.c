#include "symtab.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void yyerror(const char *s);
extern int line_has_error;

struct Symbol {
    char *name;
    double value;
};

static struct Symbol *symbols = NULL;
static size_t symbol_count = 0;
static size_t symbol_capacity = 0;

static void ensure_capacity(void)
{
    if (symbol_count < symbol_capacity) {
        return;
    }

    size_t new_capacity = symbol_capacity == 0 ? 8 : symbol_capacity * 2;
    struct Symbol *new_symbols = realloc(symbols, new_capacity * sizeof(*new_symbols));
    if (new_symbols == NULL) {
        yyerror("out of memory");
        exit(EXIT_FAILURE);
    }

    symbols = new_symbols;
    symbol_capacity = new_capacity;
}

static struct Symbol *find_symbol(const char *name)
{
    for (size_t index = 0; index < symbol_count; ++index) {
        if (strcmp(symbols[index].name, name) == 0) {
            return &symbols[index];
        }
    }
    return NULL;
}

double lookup(const char *name)
{
    struct Symbol *symbol = find_symbol(name);
    if (symbol == NULL) {
        char message[256];
        snprintf(message, sizeof(message), "undefined variable '%s'", name);
        yyerror(message);
        return 0.0;
    }
    return symbol->value;
}

void assign(const char *name, double value)
{
    struct Symbol *symbol = find_symbol(name);
    if (symbol != NULL) {
        symbol->value = value;
        return;
    }

    ensure_capacity();
    symbols[symbol_count].name = strdup(name);
    if (symbols[symbol_count].name == NULL) {
        yyerror("out of memory");
        exit(EXIT_FAILURE);
    }
    symbols[symbol_count].value = value;
    symbol_count += 1;
}

void reset_symbol_table(void)
{
    for (size_t index = 0; index < symbol_count; ++index) {
        free(symbols[index].name);
    }
    free(symbols);
    symbols = NULL;
    symbol_count = 0;
    symbol_capacity = 0;
}
