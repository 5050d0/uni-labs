#include "table.h"
#include "misc.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
Table* table_new(size_t size)
{
    Table* table = calloc(1, sizeof(Table));
    if (table == NULL)
        return table;
    table->size = size;
    table->ks = calloc(size, sizeof(KeySpace));
    if (table->ks == NULL) {
        free(table);
        return NULL;
    }
    table->is_size_prime = is_prime(size);
    return table;
}
size_t hash1(char* bytes, size_t len)
{
    size_t hash = -1;
    for (size_t i = 0; i < len; i++) {
        hash = bytes[i] + 917689 * hash;
    }
    return hash;
}
size_t hash2(char* bytes, size_t len)
{
    size_t hash = -1;
    for (size_t i = 0; i < len; i++) {
        hash = bytes[i] + 1053293 * hash;
    }

    return hash;
}
size_t get_next_prime(size_t a)
{
    a += 1 + a % 2;
    while (!is_prime(a)) {
        a += 2;
    }
    return a;
}
char is_prime(size_t a)
{
    size_t i = 3;
    if (a % 2 == 0)
        return 0;
    while (i < (size_t)sqrt(a) + 2) {
        if (a % i == 0)
            return 0;
        i += 2;
    }
    return 1;
}
int gcd(size_t a, size_t b)
{
    size_t t;
    while (b > 0) {
        a %= b;
        t = a;
        a = b;
        b = t;
    }
    return a;
}
void get_hashes(char* key, Table* table, size_t* h1, size_t* h2)
{
    *h1 = hash1(key, strlen(key));
    *h2 = hash2(key, strlen(key)) % (table->size - 1) + 1;
    if (!table->is_size_prime) {
        while (gcd(table->size, *h2) != 1) {
            *h2 = (*h2) % table->size + 1;
        }
    }
}
status table_insert(Table* table, char* key, size_t* val)
{
    if (table_get(table, key, NULL) != ERR_NOT_FOUND) {
        free(val);
        free(key);
        return ERR_DUP;
    }
    if (table->size == table->used) {
        if (table_expand(table) != OK) {
            free(val);
            free(key);
            return ERR;
        }
    }
    KeySpace* a;
    size_t h1, h2;
    get_hashes(key, table, &h1, &h2);
    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + (h1 + i * h2) % table->size;
        if (a->busy != USED) {
            free(a->info);
            free(a->key);
            a->busy = USED;
            a->info = val;
            a->key = key;
            table->used++;
            return OK;
        }
    }

    free(val);
    free(key);
    return ERR;
}
status table_delete(Table* table, char* key)
{
    if (table->used == 0)
        return ERR_NOT_FOUND;
    KeySpace* a;
    size_t h1, h2;
    get_hashes(key, table, &h1, &h2);

    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + (h1 + i * h2) % table->size;
        if (a->busy == USED && strcmp(a->key, key) == 0) {
            a->busy = DELETED;
            table->used--;
            return OK;
        }
        if (a->busy == UNUSED) {
            return ERR_NOT_FOUND;
        }
    }
    return ERR;
}
status table_get(Table* table, char* key, size_t* ans)
{
    if (table->used == 0)
        return ERR_NOT_FOUND;
    KeySpace* a;
    size_t h1, h2;
    get_hashes(key, table, &h1, &h2);
    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + (h1 + i * h2) % table->size;
        if (a->busy == USED && strcmp(a->key, key) == 0) {
            if (ans != NULL) {
                *ans = *a->info;
            }
            return OK;
        } else if (a->busy == UNUSED) {
            return ERR_NOT_FOUND;
        }
    }
    return ERR_NOT_FOUND;
}
status table_print_all(Table* table)
{
    printf("BUSY\tKEY\tVAL\n");
    KeySpace* a;
    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + i;
        if (a->busy == UNUSED) {
            printf("UNUSED\n");
        } else {
            printf("%d\t%s\t%lu\n", a->busy, a->key, *a->info);
        }
    }
    return OK;
}
status table_print(Table* table)
{
    printf("Table (size: %lu, vals: %lu):\n", table->size, table->used);
    printf("BUSY\tKEY\tVAL\n");
    KeySpace* a;
    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + i;
        if (a->busy == USED)
            printf("\"%s\"\t%lu\n", a->key, *a->info);
    }
    return OK;
}
Table* table_read_bin(FILE* file)
{
    size_t* val = NULL;
    size_t tablelen = 0;
    char* key = NULL;
    Table* table = NULL;

    if (fread(&tablelen, sizeof(size_t), 1, file) != 1)
        goto ERR;

    table = table_new(get_next_prime(tablelen));

    size_t len = 0;
    for (size_t i = 0; i < tablelen; i++) {
        val = malloc(sizeof(size_t));
        if (val == NULL)
            goto ERR;
        if (fread(val, sizeof(size_t), 1, file) != 1) {
            free(val);
            goto ERR;
        }
        if (fread(&len, sizeof(size_t), 1, file) != 1) {
            free(val);
            goto ERR;
        }
        key = malloc(sizeof(char) * (len + 1));
        if (key == NULL) {
            free(val);
            goto ERR;
        }
        key[len] = '\0';
        if (fread(key, sizeof(char), len, file) != len) {
            free(val);
            free(key);
            goto ERR;
        }

        table_insert(table, key, val);
    }
    return table;

ERR:
    table_free(table);
    return NULL;
}
status table_write_bin(Table* table, FILE* file)
{
    KeySpace* a;
    if (fwrite(&table->used, sizeof(size_t), 1, file) != 1)
        return ERR;
    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + i;
        if (a->busy == USED) {
            if (fwrite(a->info, sizeof(size_t), 1, file) != 1)
                return ERR;
            size_t len = strlen(a->key);
            if (fwrite(&len, sizeof(size_t), 1, file) != 1)
                return ERR;
            if (len != fwrite(a->key, sizeof(char), len, file))
                return ERR;
        }
    }
    return OK;
}
void table_free(Table* table)
{
    KeySpace* a;
    for (size_t i = 0; i < table->size; i++) {
        a = table->ks + i;
        free(a->info);
        free(a->key);
    }
    free(table->ks);
    free(table);
}
status table_expand(Table* table)
{
    Table* oldtable = malloc(sizeof(Table));
    *oldtable = *table;
    table->used = 0;
    table->size = get_next_prime(oldtable->size);
    printf("Increasing table size from %lu to %lu!\n", oldtable->size,
           table->size);
    table->ks = calloc(table->size, sizeof(KeySpace));
    table->is_size_prime = 1;
    KeySpace* a;
    for (size_t i = 0; i < oldtable->size; i++) {
        a = oldtable->ks + i;
        if (a->busy == USED) {
            table_insert(table, a->key, a->info);
            a->key = NULL;
            a->info = NULL;
        }
    }

    table_free(oldtable);
    return OK;
}
