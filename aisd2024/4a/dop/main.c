#include "tree.h"
#include <stdio.h>
int func(Tree*, FILE*, FILE*);
int main(int argc, char** argv)
{
    if (argc != 3) {
        printf("Usage: %s infile outfile!\n", argv[0]);
    }
    FILE* file = fopen(argv[1], "r");
    FILE* outfile = fopen(argv[2], "w");
    if (file == NULL) {
        perror("Open failed");
        return 1;
    }
    Tree* tree = tree_new();
    func(tree, file, outfile);
    fclose(file);
    fclose(outfile);
    tree_print_cool(tree);
    tree_free(tree);
    return 0;
}

int func(Tree* tree, FILE* file, FILE* outfile)
{
    size_t a;
    while (fread(&a, sizeof(size_t), 1, file) == 1) {
        Node* node = tree_find(tree, a);
        if (node == NULL) {
            tree_insert(tree, a, 1);
        } else {
            node->data->val++;
        }
    }
    tree_print_dop(tree, outfile);
    return 0;
}
