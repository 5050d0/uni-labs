#include "table.h"
#include "misc.h"
#include <stdlib.h>
#include <string.h>
Table* table_new(void)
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
    newnode->next = table->ks;
    table->ks = newnode;

    KeySpace* node;
    for (node = newnode->next; node; node = node->next) {
        if (strcmp(key, node->key) == 0) {
            newnode->release = node->release + 1;
            break;
        }
    }
    return OK;
}
status table_delete(Table* table, char* key)
{
    if (table == NULL)
        return ERR;
    if (table->ks == NULL)
        return ERR_NOT_FOUND;
    char deleted = 0;

    KeySpace** ptrptr = &table->ks;
    for (KeySpace* node = *ptrptr; node != NULL; node = *ptrptr) {
        if (strcmp(node->key, key) == 0) {
            *ptrptr = node->next;
            free(node->info);
            free(node->key);
            free(node);
            deleted = 1;
        } else {
            ptrptr = &node->next;
        }
    }
    if (!deleted)
        return ERR_NOT_FOUND;
    return OK;
}
status table_delete_rel(Table* table, char* key, size_t rel)
{
    if (table == NULL)
        return ERR;
    if (table->ks == NULL)
        return ERR_NOT_FOUND;

    KeySpace** ptrptr = &table->ks;
    for (KeySpace* node = *ptrptr; node != NULL; node = *ptrptr) {
        if (strcmp(node->key, key) == 0 && rel == node->release) {
            *ptrptr = node->next;
            free(node->info);
            free(node->key);
            free(node);
            return OK;
        } else {
            ptrptr = &node->next;
        }
    }
    return ERR_NOT_FOUND;
}
status table_compress(Table* table, char* key)
{
    if (table == NULL)
        return ERR;
    if (table->ks == NULL)
        return OK;
    KeySpace* node;
    size_t found = 0;
    size_t maxrel = 0;
    for (node = table->ks; node != NULL; node = node->next) {
        if (strcmp(node->key, key) == 0) {
            found++;
            maxrel = node->release;
            break;
        }
    }
    if (!found) {
        return ERR_NOT_FOUND;
    }

    KeySpace** ptrptr = &table->ks;
    for (KeySpace* node = *ptrptr; node != NULL; node = *ptrptr) {
        if (maxrel != node->release && strcmp(node->key, key) == 0) {
            *ptrptr = node->next;
            free(node->info);
            free(node->key);
            free(node);
        } else {
            ptrptr = &node->next;
        }
    }
    // переделпть
    return OK;
}
void node_free(KeySpace* node)
{
    free(node->key);
    free(node->info);
    free(node);
}
Table* table_get(Table* table, char* key)
{
    Table* newtable = malloc(sizeof(Table));
    if (newtable == NULL)
        return newtable;
    newtable->ks = NULL;

    KeySpace* lastnode = NULL;
    KeySpace* newnode = NULL;
    KeySpace* node;
    for (node = table->ks; node != NULL; node = node->next) {
        if (strcmp(key, node->key) == 0) {
            newnode = calloc(1, sizeof(KeySpace));
            if (newnode == NULL) {
                table_free(table);
                return NULL;
            }
            newnode->info = malloc(sizeof(size_t));
            if (newnode->info == NULL) {
                node_free(newnode);
                table_free(table);
                return NULL;
            }

            *newnode->info = *node->info;
            newnode->key = strdup(node->key);
            if (newnode->key == NULL) {
                node_free(newnode);
                table_free(table);
                return NULL;
            }

            newnode->release = node->release;
            newnode->next = NULL;

            if (newtable->ks == NULL) {
                newtable->ks = newnode;
            } else {
                lastnode->next = newnode;
            }
            lastnode = newnode;
        }
    }
    return newtable;
}
Table* table_get_rel(Table* table, char* key, size_t rel)
{
    Table* newtable = malloc(sizeof(Table));
    if (newtable == NULL)
        return newtable;
    newtable->ks = NULL;

    KeySpace* node;
    for (node = table->ks; node != NULL; node = node->next) {
        if (strcmp(node->key, key) == 0) {
            if (node->release == rel) {
                newtable->ks = calloc(1, sizeof(KeySpace));
                if (newtable->ks == NULL) {
                    table_free(newtable);
                    return NULL;
                }
                newtable->ks->info = malloc(sizeof(size_t));
                if (newtable->ks->info == NULL) {
                    node_free(node);
                    table_free(newtable);
                    return NULL;
                }
                *newtable->ks->info = *node->info;
                newtable->ks->key = strdup(node->key);
                if (newtable->ks->key == NULL) {
                    node_free(node);
                    table_free(newtable);
                    return NULL;
                }
                newtable->ks->next = NULL;
                newtable->ks->release = rel;
                break;
            } else {
                if (node->release < rel) {
                    break;
                }
            }
        }
    }
    return newtable;
}
Table* table_read_tsv(FILE* file)
{
    Table* table = malloc(sizeof(Table));
    if (table == NULL)
        return table;
    table->ks = NULL;

    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;

    while ((getline(&line, &len, file)) != -1) {
        char* field = strtok(line, "\t\n"); // release
        if (field == NULL)
            return NULL;
        // size_t release = strtoul(field, &endptr, 10);
        // if (endptr == field || (*endptr != '\0') || (!isdigit(field[0]))) {
        //     return NULL;
        // }

        // field = strtok(NULL, "\t\n"); // key
        // if (field == NULL)
        //     return NULL;
        char* key = strdup(field);
        if (key == NULL) {
            table_free(table);
            return NULL;
        }

        field = strtok(NULL, "\t\n"); //val
        if (field == NULL) {
            table_free(table);
            return NULL;
        }
        size_t info = strtoul(field, &endptr, 10);
        size_t* infp = malloc(sizeof(size_t));
        *infp = info;
        if (infp == NULL) {
            table_free(table);
            return NULL;
        }
        if (endptr == field || (*endptr != '\0') || (!isdigit(field[0]))) {
            free(infp);
            table_free(table);
            return NULL;
        }

        table_insert(table, key, infp);
    }
    free(line);

    return table;
}
status table_print(Table* table)
{
    if (table == NULL)
        return ERR;
    if (table->ks == NULL) {
        printf("Table is empty!\n");
        return OK;
    }
    printf("Release\tKey\tVal\n");
    KeySpace* node;
    for (node = table->ks; node != NULL; node = node->next) {
        node_print(node);
    }
    return OK;
}
status node_print(KeySpace* node)
{
    if (node == NULL)
        return ERR;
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
