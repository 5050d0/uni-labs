#pragma once
#include "table.h"

typedef struct Iterator {
    KeySpace* current;
} Iterator;

Iterator iter_get(Table* table);
char iter_next(Iterator* iter);
char iter_cmp(Iterator iter1, Iterator iter2);
KeySpace iter_val(Iterator iter);
Iterator table_insert_iter(Table*, char*, size_t*);
Iterator table_delete_iter(Table* table, Iterator iter);
Iterator table_get_iter(Table*, char*, size_t);
void table_print_iter(Table*);
void iter_print(Iterator);
void iter_print_following(Iterator iter);
