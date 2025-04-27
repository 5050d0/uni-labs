#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
typedef struct Node {
    struct Node* left;
    struct Node* right;
    size_t key;
    char* data;
    size_t height;
} Node;
typedef struct Tree {
    Node* root;
} Tree;

Tree* tree_new();
Tree* tree_load(FILE*);
status tree_insert(Tree* tree, size_t key, char* val);
status tree_delete(Tree* tree, size_t key);
Node* tree_find(Tree* tree, size_t key);
Node* tree_find_min(Tree* tree);
status tree_print_traverse(Tree*, size_t);
status tree_print_cool(Tree*);
status tree_draw(Tree*);

void tree_free(Tree*);
void node_print(Node*);
void node_print_cool(Node*, char*, char, char);
