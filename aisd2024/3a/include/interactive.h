#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "iter.h"
#include "misc.h"
#include "table.h"
#include "input.h"

size_t menu();
size_t menu_iter();
status intr_insert(Table* table);
status intr_delete(Table* table);
status intr_delete_rel(Table* table);
status intr_compress(Table* table);
status intr_get(Table* table);
status intr_get_rel(Table* table);
Table* intr_read_tsv();
status intr_get_iter(Table*, Iterator*);
status intr_insert_iter(Table*, Iterator*);
status intr_delete_iter(Table*, Iterator*);
#define MENU                                   \
    "Menu:\n\t1. Print table\n"                \
    "\t2. Insert new element into table\n"     \
    "\t3. Delete element by key\n"             \
    "\t4. Delete element by key and release\n" \
    "\t5. Compress elements by key\n"          \
    "\t6. Get elements by key\n"               \
    "\t7. Get element by key and release\n"    \
    "\t8. Read table from TSV file\n"          \
    "\t0. Exit\n"                              \
    "Choose action:"
#define MENU_ITER                                                                      \
    "Menu:\n\t1. Print table\n"                                                        \
    "\t2. Print current iterator's value\n"                                            \
    "\t3. Move iterator to the next position\n"                                        \
    "\t4. Insert element into the table (and move iterator to the inserted element)\n" \
    "\t5. Get iterator by key and release\n"                                           \
    "\t6. Set iterator to be the first element\n"                                      \
    "\t7. Delete the current element\n"                                                \
    "\t8. Print all the elements after iterator\n"                                     \
    "\t0. Exit\n"                                                                      \
    "Choose action:"
