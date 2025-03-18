#include "interactive.h"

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
}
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
status intr_read_tsv(Table* table)
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return ERR;

    FILE* file = fopen(filename, "r");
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

        return ERR;
    } else {
        status st = table_read_tsv(table, file);
        fclose(file);
        return st;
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
