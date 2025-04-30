#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
typedef struct Data {
    size_t val;
    struct Data* next;
} Data;
typedef struct Node {
    struct Node* left;
    struct Node* right;
    struct Node* parent;
    size_t key;
    Data* data;
} Node;
typedef struct Tree {
    Node* root;
} Tree;

Tree* tree_new();
Tree* tree_load(FILE*);
status tree_insert(Tree* tree, size_t key, size_t val);
status tree_delete(Tree* tree, size_t key, size_t rel, char all);
Node* tree_find(Tree* tree, size_t key);
status tree_find_close(Tree* tree, size_t key, Node* ans);
status tree_print_traverse(Tree*, size_t);
status tree_print_cool(Tree*);
status tree_draw(Tree*);

void tree_free(Tree*);
void data_free(Data*);
void data_print(Data*);
void data_print_rel(Data*, size_t rel);
void node_print(Node*);
void node_print_cool(Node*, char*, char, char);
status tree_print_dop(Tree*, FILE*);
