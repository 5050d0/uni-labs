#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include "misc.h"
#include "table.h"
#include "input.h"
#include "interactive.h"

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
            intr_read_tsv(table);
            break;
        }
    }
    table_free(table);
    return 0;
}
