#include "inter.h"
#include "misc.h"
#include "tree.h"
#include <ctype.h>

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
status inter_tree_delete(Tree* tree)
{
    size_t key, val;
    char all = 0;
    printf("Enter key:");
    if (get_size_t(&key) != OK)
        return ERR;
    while (true) {
        printf("Do you want to delete all the releases? Y/N:");
        char* str;
        if (get_key(&str) != OK)
            return ERR;
        if (strlen(str) != 1)
            continue;
        if (tolower(*str) == 'y') {
            all = 1;
            val = 0;
            break;
        } else if (tolower(*str) == 'n') {
            printf("Enter release:");
            if (get_size_t(&val) != OK)
                return ERR;
            break;
        }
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
        while (true) {
            printf("Do you want to print all the releases? Y/N:");
            char* str;
            if (get_key(&str) != OK)
                return ERR;
            if (strlen(str) != 1)
                continue;
            if (tolower(*str) == 'y') {
                all = 1;
                break;
            } else if (tolower(*str) == 'n') {
                printf("Enter release:");
                if (get_size_t(&rel) != OK)
                    return ERR;
                break;
            }
        }
        if (all) {
            printf("Values:\n");
            for (data = data; data != NULL; data = data->next) {
                printf("%lu ", data->val);
            }
            printf("\n");
            return OK;
        } else {
            printf("Enter release:");
            size_t i = 0;
            if (get_size_t(&rel) != OK)
                return ERR;
            for (i = 0; i < rel; i++) {
                if (data->next == NULL && i != rel - 1) {
                    printf("Release not found!\n");
                    return OK;
                }
                data = data->next;
            }
            printf("Found val:%lu", data->val);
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
    Node* t = tree_find_close(tree, key);
    if (t == NULL) {
        printf("Error!\n");
        return ERR;
    } else if (t[0].data == NULL && t[1].data == NULL) {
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
        Data* data;
        for (data = t[0].data; data != NULL; data = data->next) {
            printf("%lu ", data->val);
        }
        for (data = t[1].data; data != NULL; data = data->next) {
            printf("%lu ", data->val);
        }
        printf("\n");
        return OK;
    }
}
Tree* inter_tree_load(Tree* tree);
