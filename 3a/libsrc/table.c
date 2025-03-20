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
        return ERR_NOT_FOUND;
    char deleted = 0;
    KeySpace* node;
    KeySpace* temp;
    while (table->ks != NULL && strcmp(table->ks->key, key) == 0) {
        node = table->ks;
        table->ks = table->ks->next;
        free(node->info);
        free(node->key);
        free(node);
        deleted = 1;
    }
    if (table->ks == NULL)
        return OK;
    node = table->ks;
    while (node->next != NULL) {
        if (strcmp(node->next->key, key) == 0) {
            temp = node->next;
            node->next = node->next->next;
            free(temp->info);
            free(temp->key);
            free(temp);
            deleted = 1;
        } else {
            node = node->next;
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

    KeySpace *node = NULL, *temp;
    if (strcmp(table->ks->key, key) == 0 && table->ks->release == rel) {
        node = table->ks;
        table->ks = table->ks->next;
        free(node->info);
        free(node->key);
        free(node);
        return OK;
    }
    node = table->ks;
    while (node->next != NULL) {
        if (node->next->release == rel && strcmp(node->next->key, key) == 0) {
            temp = node->next;
            node->next = node->next->next;
            free(temp->info);
            free(temp->key);
            free(temp);
            return OK;
        } else {
            node = node->next;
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
    KeySpace *node, *temp;
    size_t found = 0;
    size_t maxrel = 0;
    for (node = table->ks; node->next != NULL; node = node->next) {
        if (strcmp(node->key, key) == 0) {
            found++;
            maxrel = node->release;
        }
    }
    if (strcmp(node->key, key) == 0) {
        found++;
        maxrel = node->release;
    }
    if (!found) {
        return ERR_NOT_FOUND;
    }
    while (table->ks != NULL && strcmp(table->ks->key, key) == 0 &&
           table->ks->release != maxrel) {
        node = table->ks;
        table->ks = table->ks->next;
        free(node->info);
        free(node->key);
        free(node);
    }
    node = table->ks;
    while (node->next != NULL) {
        if ((node->next->release != maxrel) &&
            strcmp(node->next->key, key) == 0) {
            temp = node->next;
            node->next = node->next->next;
            free(temp->info);
            free(temp->key);
            free(temp);
        } else {
            node = node->next;
        }
    }
    return OK;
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
            newnode = malloc(sizeof(KeySpace));
            if (newnode == NULL)
                return NULL;
            newnode->info = malloc(sizeof(size_t));
            if (newnode->info == NULL)
                return NULL;

            *newnode->info = *node->info;
            newnode->key = strdup(node->key);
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
        if (strcmp(node->key, key) == 0 && node->release == rel) {
            newtable->ks = malloc(sizeof(KeySpace));
            if (newtable->ks == NULL)
                return newtable;
            newtable->ks->info = malloc(sizeof(size_t));
            *newtable->ks->info = *node->info;
            newtable->ks->key = strdup(node->key);
            newtable->ks->next = NULL;
            newtable->ks->release = rel;
            break;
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

    KeySpace* lastnode = NULL;
    ssize_t read;
    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;

    while ((read = getline(&line, &len, file)) != -1) {
        char* field = strtok(line, "\t\n"); // release
        if (field == NULL)
            return NULL;
        size_t release = strtoul(field, &endptr, 10);
        if (endptr == field || (*endptr != '\0') || (!isdigit(field[0]))) {
            return NULL;
        }

        field = strtok(NULL, "\t\n"); // key
        if (field == NULL)
            return NULL;
        char* key = strdup(field);

        field = strtok(NULL, "\t\n"); //val
        if (field == NULL)
            return NULL;
        size_t info = strtoul(field, &endptr, 10);

        if (endptr == field || (*endptr != '\0') || (!isdigit(field[0]))) {
            return NULL;
        }

        KeySpace* newnode = malloc(sizeof(KeySpace));
        if (newnode == NULL)
            return NULL;
        newnode->info = malloc(sizeof(size_t));
        if (newnode->info == NULL)
            return NULL;
        *newnode->info = info;
        newnode->key = key;
        newnode->release = release;
        newnode->next = NULL;

        if (table->ks == NULL) {
            table->ks = newnode;
            lastnode = newnode;
        } else {
            lastnode->next = newnode;
            lastnode = newnode;
        }
    }
    free(line);

    return table;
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
