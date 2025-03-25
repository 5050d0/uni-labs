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
status intr_get(Table* table);
Table* intr_read_bin();
status intr_write_bin(Table* table);

#define MENU                               \
    "Menu:\n"                              \
    "\t1.Print table\n "                   \
    "\t2.Insert new element into table\n " \
    "\t3.Delete element by key\n "         \
    "\t4.Get element by key\n "            \
    "\t5.Read table from file\n "          \
    "\t6.Write table to file\n "           \
    "\t0.Exit\n "                          \
    "Choose action:"
#define MENU_LEN 6
