#include "tree.h"
#include "misc.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

Tree* tree_new()
{
    return calloc(1, sizeof(Tree));
}
void node_free(Node* node)
{
    if (node) {
        node_free(node->left);
        node_free(node->right);
        free(node->data);
        free(node);
    }
}
void tree_free(Tree* tree)
{
    if (tree == NULL)
        return;
    node_free(tree->root);
    free(tree);
}

Tree* tree_load(FILE* file)
{
    if (file == NULL)
        return NULL;
    Tree* tree = tree_new();

    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;

    size_t counter = 0;
    size_t key = -1;
    while ((getline(&line, &len, file)) != -1) {
        if (counter % 2 == 0) {
            key = strtoul(line, &endptr, 10);
            if (endptr == line || (*endptr != '\0' && *endptr != '\n') ||
                (!isdigit(line[0]))) {
                free(line);
                tree_free(tree);
                return NULL;
            }
        } else {
            line = strtok(line, "\n");
            if (tree_insert(tree, key, strdup(line)) != OK) {
                free(line);
                tree_free(tree);
                return NULL;
            }
        }
        counter++;
    }
    free(line);
    if (counter % 2 != 0) {
        tree_free(tree);
        return NULL;
    }
    return tree;
}

size_t get_height(Node* node)
{
    if (node)
        return node->height;
    return 0;
}
int get_balance(Node* node)
{
    if (!node)
        return 0;
    return get_height(node->left) - get_height(node->right);
}
int max(int a, int b)
{
    return a > b ? a : b;
}
Node* right_rotate(Node* node)
{
    Node* a = node->left;
    Node* b = a->right;

    a->right = node;
    node->left = b;

    node->height = max(get_height(node->left), get_height(node->right)) + 1;
    a->height = max(get_height(a->left), get_height(a->right)) + 1;
    return a;
}
Node* left_rotate(Node* node)
{
    Node* a = node->right;
    Node* b = a->left;

    a->left = node;
    node->right = b;

    node->height = max(get_height(node->left), get_height(node->right)) + 1;
    a->height = max(get_height(a->left), get_height(a->right)) + 1;
    return a;
}
Node* node_insert(Node* node, size_t key, char* val)
{
    if (!node) {
        Node* node = calloc(1, sizeof(Node));
        if (!node)
            return NULL;
        node->data = val;
        node->key = key;
        node->height = 1;
        return node;
    }
    if (key < node->key)
        node->left = node_insert(node->left, key, val);
    else if (key > node->key)
        node->right = node_insert(node->right, key, val);

    node->height = max(get_height(node->left), get_height(node->right)) + 1;

    int balance = get_balance(node);

    if (balance == 2) {
        if (key < node->left->key)
            return right_rotate(node);
        else {
            node->left = left_rotate(node->left);
            return right_rotate(node);
        }
    } else if (balance == -2) {
        if (key > node->right->key)
            return left_rotate(node);
        else {
            node->right = right_rotate(node->right);
            return left_rotate(node);
        }
    }

    return node;
}
status tree_insert(Tree* tree, size_t key, char* val)
{
    if (tree == NULL)
        return ERR;
    if (tree_find(tree, key))
        return ERR_DUP;
    if (tree->root) {
        tree->root = node_insert(tree->root, key, val);
        if (!tree->root) {
            return ERR;
        }
        return OK;
    } else {
        Node* node = calloc(1, sizeof(Node));
        if (!node)
            return ERR_MEM;
        node->data = val;
        node->key = key;
        node->height = 1;
        tree->root = node;

        return OK;
    }
}
Node* next(Node* node)
{
    if (node->right != NULL) {
        node = node->right;
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }
    return NULL;
}

Node* node_delete(Node* node, size_t key)
{
    if (!node)
        return node;

    if (key < node->key)
        node->left = node_delete(node->left, key);
    else if (key > node->key)
        node->right = node_delete(node->right, key);
    else {
        if ((!node->right) || (!node->left)) {
            Node* t = node->left ? node->left : node->right;
            if (!t) {
                free(node->data);
                free(node);
                node = NULL;
            } else {
                free(node->data);
                *node = *t;
                free(t);
            }
        } else {
            Node* t = next(node);
            node->key = t->key;
            free(node->data);
            node->data = t->data;
            t->data = NULL;
            node->right = node_delete(node->right, t->key);
        }
    }
    if (!node)
        return node;

    node->height = 1 + max(get_height(node->left), get_height(node->right));

    int balance = get_balance(node);

    if (balance == 2) {
        if (get_balance(node->left) >= 0)
            return right_rotate(node);
        else {
            node->left = left_rotate(node->left);
            return right_rotate(node);
        }
    } else if (balance == -2) {
        if (get_balance(node->right) <= 0)
            return left_rotate(node);
        else {
            node->right = right_rotate(node->right);
            return left_rotate(node);
        }
    }

    return node;
}

status tree_delete(Tree* tree, size_t key)
{
    Node* node = tree_find(tree, key);
    if (node == NULL)
        return ERR_NOT_FOUND;
    tree->root = node_delete(tree->root, key);
    return OK;
}
Node* tree_find(Tree* tree, size_t key)
{
    if (tree == NULL || tree->root == NULL)
        return NULL;

    Node** ptrptr = &tree->root;

    while (*ptrptr != NULL) {
        if ((*ptrptr)->key == key) {
            return (*ptrptr);
        } else if (key > (*ptrptr)->key) {
            ptrptr = &(*ptrptr)->right;
        } else {
            ptrptr = &(*ptrptr)->left;
        }
    }
    return NULL;
}
Node* tree_find_min(Tree* tree)
{
    if (tree == NULL)
        return NULL;
    Node* node = tree->root;

    while (node && node->left) {
        node = node->left;
    }
    return node;
}
void node_print(Node* node)
{
    if (node)
        printf("%lu:\"%s\"", node->key, node->data);
}
char node_print_traverse(Node* node, size_t n)
{
    if (!node)
        return 0;
    char a = node_print_traverse(node->left, n) |
             node_print_traverse(node->right, n);
    if (node->key <= n) {
        node_print(node);
        printf("\n");
        a = 1;
    }
    return a;
}
status tree_print_traverse(Tree* tree, size_t n)
{
    if (tree == NULL)
        return ERR;
    if (!node_print_traverse(tree->root, n)) {
        printf("No values found!\n");
    }
    return OK;
}
status tree_print_cool(Tree* tree)
{
    if (tree == NULL)
        return ERR;
    if (tree->root == NULL) {
        printf("Tree is empty!\n");
        return OK;
    }
    node_print_cool(tree->root, "", 1, 0);
    return OK;
}

#define UGOL "└── "
#define T_OBR "├── "
#define LINE "│   "
#define SPACE "    "
void node_print_cool(Node* node, char* prefix, char root, char last)
{
    if (!node) {
        if (!root)
            printf("%s%s\n", prefix, last ? UGOL : T_OBR);
        return;
    }

    if (root) {
        printf("%lu\n", node->key);
    } else {
        printf("%s%s%lu\n", prefix, last ? UGOL : T_OBR, node->key);
    }

    if (node->left == NULL && node->right == NULL)
        return;

    char* spacer = (root || last) ? SPACE : LINE;
    size_t len = strlen(prefix) + strlen(spacer) + 1;
    char* new_prefix = malloc(len);
    if (new_prefix == NULL) {
        printf("Memory error!\n");
        return;
    }

    strcpy(new_prefix, prefix);
    strcat(new_prefix, spacer);

    if (node->left != NULL && node->right != NULL) {
        node_print_cool(node->left, new_prefix, 0, 0);
        node_print_cool(node->right, new_prefix, 0, 1);
    } else if (node->left != NULL) {
        node_print_cool(node->left, new_prefix, 0, 1);
    } else if (node->right != NULL) {
        node_print_cool(node->right, new_prefix, 0, 1);
    }
    free(new_prefix);
}
void node_draw(Node* node, FILE* file)
{
    if (!node)
        return;
    // fprintf(file, "%lu [label=\"%lu %lu\"]\n", node->key, node->key,
    //         node->height);
    fprintf(file, "%lu [label=\"%lu\"]\n", node->key, node->key);
    if (node->left != NULL)
        fprintf(file, "%lu->%lu\n", node->key, node->left->key);
    if (node->right != NULL)
        fprintf(file, "%lu->%lu\n", node->key, node->right->key);
    node_draw(node->right, file);
    node_draw(node->left, file);
}
status tree_draw(Tree* tree)
{
    if (tree == NULL)
        return ERR;

    FILE* file = fopen("tree.dot", "w");
    if (file == NULL)
        printf("Error writing to tree.dot, can't draw a tree!\n");

    fprintf(file, "digraph Tree {\n");
    fprintf(file, "node [shape=circle];\n");

    node_draw(tree->root, file);

    fprintf(file, "}\n");
    fclose(file);

    system("dot -Tpng tree.dot -o tree.png");
    system("viu tree.png");

    return OK;
}
