#include "tree.h"
#include "input.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int tree_build(Tree*, FILE*, char*);
int main(int argc, char** argv)
{
    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (!file) {
        perror("Can't open file!");
    }
    char* endptr = NULL;
    // size_t read = strtoul(argv[2], &endptr, 10);
    // if (endptr == argv[2] || (*endptr != '\0' && *endptr != '\n') ||
    //     (!isdigit(argv[2][0]))) {
    //     printf("Usage: %s filename number\n", argv[0]);
    //     return 1;
    // }
    Tree* tree = tree_new();
    if (tree_build(tree, file, argv[0]) != 0) {
        printf("Error building tree!\n");
        return 1;
    }
    fclose(file);
    char run = 1;
    size_t a;
    while (run) {
        printf("Enter the number:");
        if (get_size_t(&a) != 0) {
            printf("Exiting...\n");
            run = 0;
            continue;
        }
        Node* node = tree_find(tree, a);
        if (!node) {
            printf("Number not found!\n");
        } else {
            printf("%s\n", node->data);
        }
    }
    tree_free(tree);
    return 0;
}

int tree_build(Tree* tree, FILE* file, char* filename)
{
    size_t a;
    size_t i = 1;
    size_t j;
    char* line = NULL;
    char* endptr = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, file);
    while (read != -1) {
        j = 1;
        char* num = strtok(line, ", \n\t");
        while (num) {
            a = strtoul(num, &endptr, 10);
            if (endptr == num || (*endptr != '\0' && *endptr != '\n') ||
                (!isdigit(num[0]))) {
                free(num);
                return 1;
            }

            char* val = calloc(strlen(filename) + 50, 1);
            if (!val)
                return 1;
            sprintf(val, "%s:%lu:%lu", filename, i, j);
            if (tree_insert(tree, a, val) != OK) {
                free(val);
            }
            num = strtok(NULL, ", \n\t");
            j++;
        }
        i++;
        read = getline(&line, &len, file);
    }
    free(line);
    return 0;
}
