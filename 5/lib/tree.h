
#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
typedef struct tree_node {
    struct tree_node* left;
    struct tree_node* right;
    size_t key;
    size_t data;
    size_t height;
} tree_node;
typedef struct Tree {
    tree_node* root;
} Tree;

Tree* tree_new();
Tree* tree_load(FILE*);
status tree_insert(Tree* tree, size_t key, size_t val);
status tree_delete(Tree* tree, size_t key);
tree_node* tree_find(Tree* tree, size_t key);
tree_node* tree_find_min(Tree* tree);
status tree_print_traverse(Tree*, size_t);

void tree_free(Tree*);
status tree_delete_exact(Tree* tree, size_t key, size_t val);
