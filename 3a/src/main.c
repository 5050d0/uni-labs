#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "misc.h"
#include "table.h"
#include "iter.h"
#include "interactive.h"

int main()
{
#ifdef USE_ITER
    Iterator iter = { NULL };
#endif
    Table* table = table_new();
    size_t a;
    char run = 1;
    while (run == 1) {
#ifndef USE_ITER
        a = menu();
        switch (a) {
        case 0:
            run = 0;
            printf("Exiting...\n");
            break;
        case 1:
            if (table_print(table) == ERR) {
                printf("Error printing the table!\n");
                run = 0;
            }
            break;
        case 2:
            if (intr_insert(table) == ERR) {
                printf("Error inserting!\n");
                run = 0;
            }
            break;
        case 3:
            switch (intr_delete(table)) {
            case ERR:
                printf("Error deleting!\n");
                run = 0;
                break;
            case ERR_NOT_FOUND:
                printf("Key not found!\n");
                break;
            case OK:
                break;
            }
            break;
        case 4:
            switch (intr_delete_rel(table)) {
            case ERR:
                printf("Error deleting!\n");
                run = 0;
                break;
            case ERR_NOT_FOUND:
                printf("Key and release pair not found!\n");
                break;
            case OK:
                break;
            }
            break;
        case 5:
            switch (intr_compress(table)) {
            case ERR:
                printf("Error compressing!\n");
                run = 0;
                break;
            case ERR_NOT_FOUND:
                printf("Key not found!\n");
                break;
            case OK:
                break;
            }
            break;
        case 6:
            switch (intr_get(table)) {
            case ERR:
                printf("Error getting values!\n");
                run = 0;
                break;
            case ERR_NOT_FOUND:
                printf("Key not found!\n");
                break;
            case OK:
                break;
            }
            break;
        case 7:
            switch (intr_get_rel(table)) {
            case ERR:
                printf("Error getting value!\n");
                run = 0;
                break;
            case ERR_NOT_FOUND:
                printf("Key and release pair not found!\n");
                break;
            case OK:
                break;
            }
            break;
        case 8:
            Table* newtable = intr_read_tsv();
            if (newtable == NULL) {
                printf("Error reading file!\n");
            } else {
                table_free(table);
                table = newtable;
            }
            break;
        }
#else
        a = menu_iter();
        switch (a) {
        case 0:
            run = 0;
            printf("Exiting...\n");
            break;
        case 1:
            if (table_print(table) == ERR)
                run = 0;
            break;
        case 2:
            if (iter.current == NULL) {
                printf("Iterator is empty!\n");
            } else {
                iter_print(iter);
            }
            break;
        case 3:
            if (iter_next(&iter) == 0) {
                printf(
                    "Can't move to the next as this element is the last one!\n");
            } else {
                printf("Moved to the next element\n");
                iter_print(iter);
            }
            break;
        case 4:
            if (intr_insert_iter(table, &iter) == ERR)
                run = 0;
            break;
        case 5:
            if (intr_get_iter(table, &iter) == ERR)
                run = 0;
            break;
        case 6:
            iter = iter_get(table);
            break;
        case 7:
            if (intr_delete_iter(table, &iter) == ERR)
                run = 0;
            break;
        case 8:
            if (iter.current != NULL)
                iter_print_following(iter);
            else {
                printf("Iterator is empty!\n");
            }
            break;
        }
#endif
    }
    table_free(table);
    return 0;
}
