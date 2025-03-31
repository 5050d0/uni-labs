#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
#include "table.h"
#include "interactive.h"

int main()
{
    printf("Enter table size:\n");
    size_t size;
    if (get_size_t(&size) != OK) {
        printf("Exiting...\n");
        return 0;
    }
    if (!is_prime(size)) {
        printf("Table size (%lu) is not prime!\n", size);
        size = get_next_prime(size);
        printf("Increasing it to the next prime (%lu)!\n", size);
    }
    Table* table = table_new(size);
    size_t a = 2;
    a = get_next_prime(a);
    printf("\n%lu\n", a);

    char run = 1;
    while (run == 1) {
        a = menu();
        switch (a) {
        case 0:
            run = 0;
            printf("Exiting...\n");
            break;
        case 1:
            if (table_print_all(table) == ERR)
                run = 0;
            break;
        case 2:
            if (intr_insert(table) == ERR)
                run = 0;
            break;
        case 3:
            if (intr_delete(table) == ERR)
                run = 0;
            break;
        case 4:
            if (intr_get(table) == ERR)
                run = 0;
            break;
        case 5:
            Table* newtable = intr_read_bin();
            if (newtable == NULL) {
                printf("Error reading file!\n");
            } else {
                table_free(table);
                table = newtable;
            }
            break;
        case 6:
            if (intr_write_bin(table) == ERR)
                printf("Error reading file!\n");
            break;
        }
    }
    table_free(table);
    return 0;
}
