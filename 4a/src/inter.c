#include "inter.h"
#include "input.h"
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
    size_t key, val;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;
    printf("Enter val:");
    if (get_size_t(&val) != OK)
        return ERR;
    status t = tree_insert(tree, key, val);
    if (t == ERR_MEM) {
        printf("Error inserting! (malloc failed)\n");
        return OK;
    } else if (t == ERR) {
        printf("Error inserting!\n");
        return ERR;
    }
    return OK;
}
status inter_tree_print_traversal(Tree* tree)
{
    size_t n;
    printf("Enter the required number of decimal places:");
    if (get_size_t_limited(&n, 1, -1) != OK)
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

    printf("Do you want to delete all the releases? Y/N:");
    char* str;
    all = get_yn();
    if (all == 2)
        return ERR;
    else if (all == 0) {
        printf("Enter release:");
        if (get_size_t(&val) != OK)
            return ERR;
    }
    status t = tree_delete(tree, key, val, all);
    if (t == ERR_MEM) {
        printf("Error inserting! (malloc failed)\n");
        return OK;
    } else if (t == ERR) {
        printf("Error inserting!\n");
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
        return OK;
    }
    return inter_data_print(node->data);
}
status inter_data_print(Data* data)
{
    if (data == NULL) {
        printf("Key not found!\n");
        return OK;
    } else if (data->next == NULL) {
        printf("Found val:%lu\n", data->val);
        return OK;
    } else {
        printf("Do you want to print all the releases? Y/N:");
        char* str;
        size_t rel;
        char all = get_yn();
        switch (all) {
        case 2:
            return ERR;
        case 1:
            printf("Values:\n");
            data_print(data);
            printf("\n");
            return OK;
        case 0:
            printf("Enter release:");
            size_t i = 0;
            if (get_size_t(&rel) != OK)
                return ERR;
            data_print_rel(data, rel);
            printf("\n");
            return OK;
        }
    }
    return ERR;
}
status inter_tree_find_closest(Tree* tree)
{
    size_t key;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;

    Node t[2];
    t[0].data = NULL;
    t[1].data = NULL;

    if (tree_find_close(tree, key, t) != OK)
        return ERR;

    switch ((t[0].data != NULL) + (t[1].data != NULL)) {
    case 0:
        printf("Not found!\n");
        return OK;
    case 1:
        Node node = t[0].data != NULL ? t[0] : t[1];
        printf("Found key %lu\n", node.key);
        return inter_data_print(node.data);
    case 2:
        printf("Found two keys the same distance from the value: %lu and %lu\n",
               t[0].key, t[1].key);
        printf(
            "If you would like to print both, enter 0, otherwise enter 1 for the lesser and 2 for the greater:");
        size_t a;
        if (get_size_t_limited(&a, 0, 2) != OK)
            return ERR;

        switch (a) {
        case 0:
            printf("The lesser:\n");
            if (inter_data_print(t[0].data) != OK)
                return ERR;
            printf("The greater:\n");
            return inter_data_print(t[1].data);
        case 1:
            return inter_data_print(t[0].data);
        case 2:
            return inter_data_print(t[1].data);
        }
    }
    return ERR;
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
