#ifndef SYMTAB_H
#define SYMTAB_H

#ifdef __cplusplus
extern "C" {
#endif

double lookup(const char *name);
void assign(const char *name, double value);
void reset_symbol_table(void);

#ifdef __cplusplus
}
#endif

#endif
