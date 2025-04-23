#include "tree.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
int main(int argc, char** argv)
{
    srand(time(NULL));
    if (argc != 2)
        return 1;
    size_t n = strtoul(argv[1], NULL, 10);
    size_t cycle = 100000;
    clock_t insert = 0;
    clock_t delete = 0;
    clock_t find = 0;
    clock_t find_close = 0;
    clock_t timer = 0;
    Node t[2];
    // tree_print_cool(tree);
    // tree_draw(tree);

    Tree* tree = tree_new();
    for (size_t i = 0; i < n; i++) {
        tree_insert(tree, rand(), rand());
    }
    timer = clock();
    for (size_t i = 0; i < cycle; i++)
        tree_find(tree, rand());
    find += clock() - timer;

    timer = clock();
    for (size_t i = 0; i < cycle; i++)
        tree_find_close(tree, rand(), t);
    find_close += clock() - timer;

    timer = clock();
    for (size_t i = 0; i < cycle; i++)
        tree_delete(tree, rand(), 0, 1);
    delete += clock() - timer;

    // Пересоздаем дерево из-за изменений при удалении

    tree_free(tree);
    tree = tree_new();
    for (size_t i = 0; i < n; i++) {
        tree_insert(tree, rand(), rand());
    }

    timer = clock();
    for (size_t i = 0; i < cycle; i++)
        tree_insert(tree, rand(), rand());
    insert += clock() - timer;

    printf("%.16lf\n", (double)(insert) / CLOCKS_PER_SEC);
    printf("%.16lf\n", (double)(delete) / CLOCKS_PER_SEC);
    printf("%.16lf\n", (double)(find) / CLOCKS_PER_SEC);
    printf("%.16lf\n", (double)(find_close) / CLOCKS_PER_SEC);
    tree_free(tree);
    return 0;
}
