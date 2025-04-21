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

    printf("Do you want to print all the releases? Y/N:");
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
    size_t key, rel;
    char all = 0;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;
    Data* data = tree_find(tree, key)->data;
    if (data == NULL) {
        printf("Key not found!\n");
        return OK;
    } else if (data->next == NULL) {
        printf("Found val:%lu", data->val);
        return OK;
    } else {
        printf("Do you want to print all the releases? Y/N:");
        char* str;
        all = get_yn();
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

    if (t[0].data == NULL && t[1].data == NULL) {
        printf("Not found!\n");
        return OK;
    } else {
        if (t[0].data == NULL || t[1].data == NULL) {
            printf("Found key:");
            size_t key = t[0].data != NULL ? t[0].key : t[1].key;
            printf("%lu\n", key);
        } else {
            printf("Found keys:%lu, %lu\n", t[0].key, t[1].key);
        }
        printf("Values:\n");
        data_print(t[0].data);
        data_print(t[1].data);
        printf("\n");
        return OK;
    }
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
