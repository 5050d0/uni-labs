#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "tree.h"
#include "misc.h"
#include "input.c"
size_t menu();
#define MENU                                 \
    "Menu:\n"                                \
    "\t1.Insert element into the tree\n"     \
    "\t2.Delete element from the tree\n"     \
    "\t3.Find element in the tree\n"         \
    "\t4.Find closest element in the tree\n" \
    "\t5.Print tree traversal (LNR)\n"       \
    "\t6.Print tree"                         \
    "\t7.Output tree as .svg file\n"         \
    "\t8.Load tree from text file\n"         \
    "\t0.Exit program"
#define MENU_LEN 8
status inter_tree_insert(Tree* tree);
status inter_tree_delete(Tree* tree);
status inter_tree_find(Tree* tree);
status inter_tree_find_closest(Tree* tree);
status inter_tree_print_LNR(Tree* tree);
status inter_tree_print_cool(Tree* tree);
status inter_tree_draw(Tree* tree);
Tree* inter_tree_load();
