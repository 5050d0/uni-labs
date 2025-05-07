#include "inter.h"
#include "input.h"
#include "misc.h"
#include "tree.h"

size_t menu()
{
    printf(MENU);
    size_t a;
    if (get_size_t_limited(&a, 0, MENU_LEN) == OK) {
        return a;
    } else {
        return 0;
    }
}
status inter_tree_insert(Tree* tree)
{
    size_t key;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;
    printf("Enter val:");
    char* val = NULL;
    if (get_key(&val) != OK)
        return ERR;
    switch (tree_insert(tree, key, val)) {
    case ERR_MEM:
        printf("Error inserting! (malloc failed)\n");
        free(val);
        return OK;
    case ERR_DUP:
        printf("Key is already in the tree!\n");
        free(val);
        return OK;
    case ERR:
        printf("Error inserting!\n");
        free(val);
        return ERR;
    }
    return OK;
}
status inter_tree_print_traversal(Tree* tree)
{
    size_t n;
    printf("Enter the maximum key:");
    if (get_size_t(&n) != OK)
        return ERR;
    tree_print_traverse(tree, n);
    return OK;
}
status inter_tree_delete(Tree* tree)
{
    size_t key, val;
    char all = 0;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;

    switch (tree_delete(tree, key)) {
    case ERR_NOT_FOUND:
        printf("Key not found!\n");
        return OK;
    case ERR_MEM:
        printf("Error deleting! (malloc failed)\n");
        return OK;
    case ERR:
        printf("Error deleting!\n");
        return ERR;
    }
    return OK;
}
status inter_tree_find(Tree* tree)
{
    size_t key;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;
    Node* node = tree_find(tree, key);
    if (!node) {
        printf("Key not found!\n");
    } else {
        printf("Value:\n%s\n", node->data);
    }
    return OK;
}
status inter_tree_find_min(Tree* tree)
{
    Node* node = tree_find_min(tree);
    if (node == NULL) {
        printf("Min not found! Is tree empty?\n");
    } else {
        printf("Key:\n%lu\nValue:\n%s\n", node->key, node->data);
    }
    return OK;
}
Tree* inter_tree_load()
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return NULL;

    FILE* file = fopen(filename, "r");
    free(filename);
    if (file == NULL) {
        perror("Open failed");
        return NULL;
    } else {
        Tree* tree = tree_load(file);
        fclose(file);
        return tree;
    }
}
