#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "misc.h"
#include "table.h"
#include "input.h"

size_t menu();
status intr_insert(Table* table);
status intr_delete(Table* table);
status intr_delete_rel(Table* table);
status intr_compress(Table* table);
status intr_get(Table* table);
status intr_get_rel(Table* table);
status intr_read_tsv(Table* table);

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
