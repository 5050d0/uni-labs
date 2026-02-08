#include "iter.h"
#include "table.h"
#include "misc.h"
#include <stdio.h>
Iterator iter_get(Table* table)
{
    Iterator iter = { NULL };
    if (table != NULL)
        iter.current = table->ks;
    return iter;
}
char iter_next(Iterator* iter)
{
    if (iter->current == NULL) {
        return 0;
    }
    if (iter->current->next != NULL) {
        iter->current = iter->current->next;
        return 1;
    } else {
        return 0;
    }
}
char iter_cmp(Iterator iter1, Iterator iter2)
{
    return iter1.current == iter2.current;
}
KeySpace iter_val(Iterator iter)
{
    KeySpace a = { iter.current->key, iter.current->release, iter.current->info,
                   NULL };
    return a;
}

Iterator table_insert_iter(Table* table, char* key, size_t* val)
{
    status a = table_insert(table, key, val);
    if (a != OK) {
        Iterator iter = { NULL };
        return iter;
    } else {
        return iter_get(table);
    }
}
Iterator table_delete_iter(Table* table, Iterator iter)
{
    Iterator newiter = { NULL };
    if (table == NULL)
        return newiter;
    if (table->ks == NULL)
        return newiter;

    KeySpace** ptrptr = &table->ks;
    for (KeySpace* node = *ptrptr; node != NULL; node = *ptrptr) {
        if (node == iter.current) {
            newiter.current = node->next;
            *ptrptr = node->next;
            free(node->info);
            free(node->key);
            free(node);
            return newiter;
        } else {
            ptrptr = &node->next;
        }
    }
    return newiter;
}
Iterator table_get_iter(Table* table, char* key, size_t rel)
{
    Iterator iter = { NULL };
    KeySpace* node;
    for (node = table->ks; node != NULL; node = node->next) {
        if (strcmp(node->key, key) == 0) {
            if (node->release == rel) {
                iter.current = node;
                break;
            } else {
                if (node->release < rel) {
                    break;
                }
            }
        }
    }
    return iter;
}
void table_print_iter(Table* table)
{
    iter_print_following(iter_get(table));
}
void iter_print(Iterator iter)
{
    if (iter.current == NULL) {
        printf("Iterator is empty\n");
    } else {
        printf("Iterator:\n\tRelease:%lu\n\tKey:\"%s\"\n\tValue:%lu\n",
               iter.current->release, iter.current->key, *iter.current->info);
    }
}
void iter_print_following(Iterator iter)
{
    char run = 1;
    printf("REL\tKEY\tVAL\n");
    while (run) {
        printf("%lu\t%s\t%lu\n", iter.current->release, iter.current->key,
               *iter.current->info);
        run = iter_next(&iter);
    }
}
