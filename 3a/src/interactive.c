#include "interactive.h"
#include "misc.h"
#include "table.h"
#include "iter.h"

size_t menu_iter()
{
    printf(MENU_ITER);
    size_t a;
    if (get_size_t_limited(&a, 0, 7) == OK) {
        return a;
    } else {
        return 0;
    }
}

status intr_get_iter(Table* table, Iterator* iter)
{
    char* key;
    status t;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK)
        return t;

    size_t rel;
    printf("Enter release:");
    if (get_size_t(&rel) != OK)
        return ERR;

    *iter = table_insert_iter(table, key, &rel);
    free(key);
    return OK;
}
status intr_insert_iter(Table* table, Iterator* iter)
{
    status t;
    char* key;
    size_t* val = malloc(sizeof(size_t));
    if (val == NULL)
        return ERR;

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
    *iter = table_insert_iter(table, key, val);
    if (iter->current == NULL)
        return ERR;
    return OK;
}
status intr_delete_iter(Table* table, Iterator* iter)
{
    if (iter->current == NULL) {
        printf("Iter is empty!\n");
        return OK;
    }
    *iter = table_delete_iter(table, *iter);
    return OK;
}
status intr_insert(Table* table)
{
    status t;
    char* key;
    size_t* val = malloc(sizeof(size_t));
    if (val == NULL)
        return ERR;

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
    return table_insert(table, key, val);
}
status intr_delete(Table* table)
{
    char* key;
    status t;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK)
        return t;

    status st = table_delete(table, key);
    free(key);
    return st;
}
status intr_delete_rel(Table* table)
{
    char* key;
    status t;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK)
        return t;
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
    status t;
    char* key;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK)
        return t;
    status st = table_compress(table, key);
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

    Table* newtable = table_get(table, key);

    if (newtable != NULL && newtable->ks == NULL) {
        return ERR_NOT_FOUND;
    }
    if (table_print(newtable) != OK)
        return ERR;
    free(key);
    table_free(newtable);
    return OK;
}
status intr_get_rel(Table* table)
{
    char* key;
    status t;
    printf("Enter key:");
    if ((t = get_key(&key)) != OK)
        return t;

    size_t rel;
    printf("Enter release:");
    if (get_size_t(&rel) != OK)
        return ERR;

    Table* newtable = table_get_rel(table, key, rel);
    if (newtable != NULL && newtable->ks == NULL) {
        return ERR_NOT_FOUND;
    }
    if (table_print(newtable) != OK)
        return ERR;
    table_free(newtable);
    free(key);
    return OK;
}
Table* intr_read_tsv()
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return NULL;

    FILE* file = fopen(filename, "r");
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
        Table* table = table_read_tsv(file);
        fclose(file);
        return table;
    }
}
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
