#include "interactive.h"
#include "misc.h"
#include <stdio.h>

status intr_insert(Table* table)
{
    status t;
    char* key;
    size_t* val = malloc(sizeof(size_t));
    if (val == NULL) {
        printf("Memory error!");
        return ERR;
    }

    printf("Enter key:");
    if ((t = get_key(&key)) != OK) {
        free(key);
        free(val);
        return t;
    }
    printf("Enter value:");
    if (get_size_t(val) != OK) {
        free(key);
        free(val);
        return ERR;
    }
    switch (table_insert(table, key, val)) {
    case ERR:
        printf("Error!\n");
        return ERR;
        break;
    case ERR_FULL:
        printf(
            "Cannot insert, table is full!\n"); // Так-то это не может произойти, ведь расширение автоматическое
        break;
    case ERR_DUP:
        printf("Cannot insert, key already busy!\n");
        break;
    }
    return OK;
}
status intr_delete(Table* table)
{
    char* key;
    status t;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK) {
        printf("Error!\n");
        return t;
    }

    status st = table_delete(table, key);
    switch (st) {
    case ERR_NOT_FOUND:
        printf("Key not found!\n");
        break;
    case ERR:
        return ERR;
        break;
    }
    free(key);
    return st;
}
status intr_get(Table* table)
{
    status t;
    char* key;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK)
        return t;
    size_t val;
    switch (table_get(table, key, &val)) {
    case OK:
        printf("Value: %lu\n", val);
        break;
    case ERR:
        free(key);
        printf("Error!\n");
        return ERR;
        break;
    case ERR_NOT_FOUND:
        free(key);
        printf("Key not found!");
        return ERR_NOT_FOUND;
        break;
    }

    free(key);
    return OK;
}
Table* intr_read_bin()
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return NULL;

    FILE* file = fopen(filename, "rb");
    free(filename);
    if (file == NULL) {
        switch (errno) {
        case EACCES:
            printf("File access not allowed!\n");
            break;
        case EBUSY:
            printf("File busy!\n");
            break;
        case ENOMEM:
            printf("Insufficient memory!\n");
            break;
        case ENOENT:
            printf("No such file!\n");
            break;
        default:
            printf("Error accessing file!\n");
            break;
        }
        return NULL;
    } else {
        Table* table = table_read_bin(file);
        fclose(file);
        return table;
    }
}
status intr_write_bin(Table* table)
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return ERR;

    FILE* file = fopen(filename, "wb");
    free(filename);
    if (file == NULL) {
        switch (errno) {
        case EACCES:
            printf("File access not allowed!\n");
            break;
        case EBUSY:
            printf("File busy!\n");
            break;
        case ENOMEM:
            printf("Insufficient memory!\n");
            break;
        case ENOENT:
            printf("No such file!\n");
            break;
        default:
            printf("Error accessing file!\n");
            break;
        }
        return OK;
    } else {
        status a = table_write_bin(table, file);
        if (a == ERR) {
            printf("Error writing table!\n");
        }
        fclose(file);
        return OK;
    }
}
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
