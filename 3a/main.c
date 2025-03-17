#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
#include "table.h"
#include "input.h"
#include "time.h"

size_t menu();
status intr_insert(Table* table);
status intr_delete(Table* table);
status intr_delete_rel(Table* table);
status intr_compress(Table* table);
status intr_get(Table* table);
status intr_get_rel(Table* table);
status intr_read_csv(Table* table);

#define MENU                                   \
    "Menu:\n\t1. Print table\n"                \
    "\t2. Insert new element into table\n"     \
    "\t3. Delete element by key\n"             \
    "\t4. Delete element by key and release\n" \
    "\t5. Compress elements by key\n"          \
    "\t6. Get elements by key\n"               \
    "\t7. Get element by key and release\n"    \
    "\t8. Read table from CSV file\n"          \
    "\t0. Exit\n"                              \
    "Choose action:"
int main()
{
    Table* table = table_new();
    size_t a;
    char run = 1;
    while (run == 1) {
        a = menu();
        switch (a) {
        case 0:
            run = 0;
            printf("Exiting...\n");
            break;
        case 1:
            table_print(table);
            break;
        case 2:
            intr_insert(table);
            break;
        case 3:
            intr_delete(table);
            break;
        case 4:
            intr_delete_rel(table);
            break;
        case 5:
            intr_compress(table);
            break;
        case 6:
            intr_get(table);
            break;
        case 7:
            intr_get_rel(table);
            break;
        case 8:
            intr_read_csv(table);
            break;
        }
    }
    table_free(table);
    return 0;
}

status intr_insert(Table* table)
{
    char* key;
    size_t* val = malloc(sizeof(size_t));
    if (val == NULL)
        return ERR;

    printf("Enter key:");
    if (get_key(&key) != OK) {
        free(key);
        free(val);
        return ERR;
    }
    printf("Enter value:");
    if (get_size_t(val) != OK) {
        free(key);
        free(val);
        return ERR;
    }
    return table_insert(table, key, val);
}
status intr_delete(Table* table)
{
    char* key;
    printf("Enter key:");
    if (get_key(&key) != OK)
        return ERR;

    status st = table_delete(table, key);
    free(key);
    return st;
};
status intr_delete_rel(Table* table)
{
    char* key;
    printf("Enter key:");
    if (get_key(&key) != OK)
        return ERR;
    size_t rel;
    printf("Enter release:");
    if (get_size_t(&rel) != OK)
        return ERR;
    status st = table_delete_rel(table, key, rel);
    free(key);
    return st;
}
status intr_compress(Table* table)
{
    char* key;
    printf("Enter key:");
    if (get_key(&key) != OK)
        return ERR;
    status st = table_compress(table, key);
    free(key);
    return st;
}
status intr_get(Table* table)
{
    char* key;
    printf("Enter key:");
    if (get_key(&key) != OK)
        return ERR;

    Table* newtable = table_get(table, key);

    if (table_print(newtable) != OK)
        return ERR;
    free(key);
    table_free(newtable);
    return OK;
}
status intr_get_rel(Table* table)
{
    char* key;
    printf("Enter key:");
    if (get_key(&key) != OK)
        return ERR;

    size_t rel;
    printf("Enter release:");
    if (get_size_t(&rel) != OK)
        return ERR;

    Table* newtable = table_get_rel(table, key, rel);
    if (table_print(newtable) != OK)
        return ERR;
    table_free(newtable);
    free(key);
    return OK;
}
status intr_read_csv(Table* table) {
    //todo
};

size_t menu()
{
    printf(MENU);
    size_t a;
    if (get_size_t_limited(&a, 0, 8) == OK) {
        return a;
    } else {
        return 0;
    }
}
