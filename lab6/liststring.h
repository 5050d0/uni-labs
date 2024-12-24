#ifndef LISTSTRING_H
#define LISTSTRING_H
#include "defines.h"
#include<stdlib.h>
code string_input(string*);
void string_free(string*);
void string_print(string*);
size_t string_len(string*);
string *string_sep(string *str, char sep, node **current);
void string_append(string*,char);
int string_cmp(string *a, string *b);
void string_add(string *a, string *b);
#endif
