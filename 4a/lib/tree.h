#pragma once
#include <stdlib.h>
#include <stdio.h>

typedef enum treestatus {
    OK = 0,
    ERR = 1,
    ERR_MEM = 2,
    ERR_NOT_FOUND = 3,
    ERR_REL_NOT_FOUND = 4
} treestatus;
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
treestatus tree_insert(Tree* tree, size_t key, size_t val);
treestatus tree_delete(Tree* tree, size_t key, size_t rel, char all);
Node* tree_find(Tree* tree, size_t key);
Node* tree_find_close(Tree* tree, size_t key); // Node[2]
treestatus tree_print(Tree*);
treestatus tree_print_cool(Tree*);
treestatus tree_draw(Tree*);

void tree_free(Tree*);
void node_free(Node*);
void data_free(Data*);
