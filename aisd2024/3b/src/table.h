#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
#include <string.h>
typedef enum Busy { UNUSED = 0, USED = 1, DELETED = 2 } Busy;
typedef struct KeySpace {
    char* key;
    Busy busy;
    size_t* info;
} KeySpace;
typedef struct Table {
    KeySpace* ks;
    size_t size;
    char is_size_prime;
    size_t used;
} Table;

void table_free(Table*);
Table* table_new(size_t size);
Table* table_read_bin(FILE*);

status table_write_bin(Table*, FILE*);
status table_insert(Table*, char* key, size_t* val);
status table_delete(Table*, char* key);
status table_get(Table*, char* key, size_t* ans);
status table_expand(Table* table);
status table_print(Table*);
status table_print_all(Table*);

size_t get_next_prime(size_t a);
char is_prime(size_t a);
size_t hash1(char*, size_t);
size_t hash2(char*, size_t);
