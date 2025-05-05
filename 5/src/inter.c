#include "inter.h"
#include "misc.h"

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
Tree* inter_tree_load()
{
    char* filename;
    printf("Enter filename:");
    if (get_key(&filename) != OK)
        return NULL;

    FILE* file = fopen(filename, "r");
    free(filename);
    if (file == NULL) {
        perror("Open failed");
        return NULL;
    } else {
        Tree* tree = tree_load(file);
        fclose(file);
        return tree;
    }
}
