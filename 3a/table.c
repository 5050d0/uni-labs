#include "table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
Table* table_new()
{
    return calloc(1, sizeof(Table));
}
status table_insert(Table* table, char* key, size_t* val)
{
    if (table == NULL)
        return ERR;
    KeySpace* newnode = malloc(sizeof(KeySpace));
    newnode->key = key;
    newnode->release = 0;
    newnode->info = val;
    newnode->next = NULL;

    if (table->ks == NULL) {
        table->ks = newnode;
    } else {
        KeySpace* node;
        for (node = table->ks; node->next != NULL; node = node->next) {
            if (strcmp(key, node->key) == 0) {
                newnode->release = node->release + 1;
            }
        }
        if (strcmp(key, node->key) == 0) {
            newnode->release = node->release + 1;
        }
        node->next = newnode;
    }

    return OK;
}
status table_delete(Table* table, char* key)
{
    if (table == NULL)
        return ERR;
    if (table->ks == NULL)
        return OK;
    KeySpace* node;
    return OK;
}
status table_delete_rel(Table*, char* key, size_t rel)
{
}
status table_compress(Table*, char* key)
{
}
Table* table_get(Table*, char* key)
{
}
Table* table_get_rel(Table*, char* key, size_t rel)
{
}
status table_read_csv(Table*, FILE*)
{
}
status table_print(Table* table)
{
    if (table == NULL)
        return ERR;
    if (table->ks == NULL)
        return OK;
    printf("Release\tKey\tVal\n");
    KeySpace* node;
    for (node = table->ks; node->next != NULL; node = node->next) {
        printf("%lu\t\"%s\"\t%lu\n", node->release, node->key, *node->info);
    }
    printf("%lu\t\"%s\"\t%lu\n", node->release, node->key, *node->info);
    return OK;
}
void table_free(Table* table)
{
    if (table == NULL) {
        return;
    } else {
        if (table->ks != NULL) {
            KeySpace* node = table->ks;
            KeySpace* tnode;
            while (node->next != NULL) {
                tnode = node;
                node = node->next;
                free(tnode->key);
                free(tnode->info);
                free(tnode);
            }
            free(node->key);
            free(node->info);
            free(node);
        }
        free(table);
    }
}
