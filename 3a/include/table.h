#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
#include <string.h>
#include <ctype.h>
typedef struct KeySpace {
    char* key;
    size_t release;
    size_t* info;
    struct KeySpace* next;
} KeySpace;
typedef struct Table {
    KeySpace* ks;
} Table;

Table* table_new(void);
status table_insert(Table*, char* key, size_t* val);
status table_delete(Table*, char* key);
status table_delete_rel(Table*, char* key, size_t rel);
status table_compress(Table*, char* key);
Table* table_get(Table*, char* key);
Table* table_get_rel(Table*, char* key, size_t rel);
status table_print(Table*);
Table* table_read_tsv(FILE*);
void table_free(Table*);

void node_free(KeySpace*);
status node_print(KeySpace*);
