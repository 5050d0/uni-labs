#include "tree.h"
#include "inter.h"
#include "input.h"
int main()
{
    size_t a;
    Tree* tree = tree_new();
    char run = 1;
    while (run == 1) {
        a = menu();
        switch (a) {
        case 0:
            run = 0;
            break;
        case 1:
            if (inter_tree_insert(tree) != OK)
                run = 0;
            break;
        case 2:
            if (inter_tree_delete(tree) != OK)
                run = 0;
            break;
        case 3:
            if (inter_tree_find(tree) != OK)
                run = 0;
            break;
        case 4:
            if (inter_tree_find_closest(tree) != OK)
                run = 0;
            break;
        case 5:
            if (inter_tree_print_traversal(tree) != OK)
                run = 0;
            break;
        case 6:
            if (tree_print_cool(tree) != OK)
                run = 0;
            break;
        case 7:
            if (tree_draw(tree) != OK)
                run = 0;
            break;
        case 8:
            Tree* newtree = inter_tree_load();
            if (newtree != NULL) {
                tree_free(tree);
                tree = newtree;
            }
            break;
        }
    }
    printf("Exiting...\n");
    tree_free(tree);
    return 0;
}
