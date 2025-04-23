#include "tree.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

Tree* tree_new()
{
    return calloc(1, sizeof(Tree));
}
void tree_free(Tree* tree)
{
    if (tree == NULL)
        return;
    Node* prev = NULL;
    Node* curr = tree->root;

    while (curr) { //ЛПК
        Node* next;
        if (prev == curr->parent) {
            if (curr->left != NULL) {
                next = curr->left;
            } else if (curr->right != NULL) {
                next = curr->right;
            } else {
                next = curr->parent;
                data_free(curr->data);
                free(curr);
            }
        } else if (prev == curr->left) {
            if (curr->right != NULL) {
                next = curr->right;
            } else {
                next = curr->parent;
                data_free(curr->data);
                free(curr);
            }
        } else {
            next = curr->parent;
            data_free(curr->data);
            free(curr);
        }

        prev = curr;
        curr = next;
    }
    free(tree);
}
Tree* tree_load(FILE* file)
{
    if (file == NULL)
        return NULL;
    Tree* tree = tree_new();

    char* line = NULL;
    size_t len = 0;
    char* endptr = NULL;

    size_t counter = 0;
    size_t key = -1;
    while ((getline(&line, &len, file)) != -1) {
        size_t read = strtoul(line, &endptr, 10);
        if (endptr == line || (*endptr != '\0' && *endptr != '\n') ||
            (!isdigit(line[0]))) {
            free(line);
            tree_free(tree);
            return NULL;
        }

        if (counter % 2 == 0) {
            key = read;
        } else {
            if (tree_insert(tree, key, read) != OK) {
                free(line);
                tree_free(tree);
                return NULL;
            }
        }
        counter++;
    }
    free(line);
    return tree;
    if (counter % 2 != 1) {
        tree_free(tree);
        return NULL;
    }
}
status tree_insert(Tree* tree, size_t key, size_t val)
{
    if (tree == NULL)
        return ERR;
    Node** ptrptr = &tree->root;
    Node* parent = NULL;
    while (*ptrptr != NULL) {
        parent = *ptrptr;
        if ((*ptrptr)->key == key) {
            Data* data;
            for (data = (*ptrptr)->data; data->next != NULL; data = data->next)
                ;
            data->next = calloc(1, sizeof(Data));
            if (data->next == NULL)
                return ERR_MEM;
            data->next->val = val;
            return OK;
        } else if (key > (*ptrptr)->key) {
            ptrptr = &(*ptrptr)->right;
        } else {
            ptrptr = &(*ptrptr)->left;
        }
    }
    Data* data = calloc(1, sizeof(Data));
    if (data == NULL)
        return ERR_MEM;

    *ptrptr = calloc(1, sizeof(Node));
    if (*ptrptr == NULL) {
        free(data);
        return ERR_MEM;
    }

    data->val = val;
    (*ptrptr)->key = key;
    (*ptrptr)->data = data;
    (*ptrptr)->parent = parent;
    return OK;
}
void data_free(Data* data)
{
    while (data->next != NULL) {
        Data* next = data->next;
        free(data);
        data = next;
    }
    free(data);
}
status data_delete_rel(Data** ptrptr, size_t rel)
{
    Data* t;
    size_t i = 0;
    for (t = *ptrptr; t != NULL; t = *ptrptr) {
        if (i == rel) {
            *ptrptr = t->next;
            free(t);
            return OK;
        } else {
            ptrptr = &t->next;
        }
    }
    return ERR_REL_NOT_FOUND;
}
Node* next(Node* node)
{
    if (node->right != NULL) {
        node = node->right;
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }
    Node* currnode = node->parent;
    while (currnode != NULL && node == currnode->right) {
        node = currnode;
        currnode = currnode->parent;
    }
    return currnode;
}
status tree_delete(Tree* tree, size_t key, size_t rel, char all)
{
    Node* node = tree_find(tree, key);
    if (node == NULL)
        return ERR_NOT_FOUND;
    if (node->data->next == NULL ||
        all) { // случай если последний элем в списке
        if (node->right == NULL && node->left == NULL) {
            if (node->parent->left == node)
                node->parent->left = NULL;
            else if (node->parent->right == node)
                node->parent->right = NULL;

            data_free(node->data);
            free(node);
            return OK;
        } else if (node->right == NULL || node->left == NULL) {
            Node** ptrptr = node->parent->left == node ? &node->parent->left :
                                                         &node->parent->right;
            Node* replac = node->left != NULL ? node->left : node->right;
            *ptrptr = replac;
            replac->parent = node->parent;

            data_free(node->data);
            free(node);
            return OK;
        } else {
            Node* successor = next(node);

            node->key = successor->key;

            Node** ptrptr = successor->parent->left == successor ?
                                &successor->parent->left :
                                &successor->parent->right;
            *ptrptr = successor->right;
            if (successor->right != NULL)
                successor->right->parent = successor->parent;

            data_free(node->data);
            node->data = successor->data;
            free(successor);

            return OK;
        }
    } else {
        return data_delete_rel(&node->data, rel);
    }
}
Node* tree_find(Tree* tree, size_t key)
{
    if (tree == NULL || tree->root == NULL)
        return NULL;

    Node** ptrptr = &tree->root;

    while (*ptrptr != NULL) {
        if ((*ptrptr)->key == key) {
            return (*ptrptr);
        } else if (key > (*ptrptr)->key) {
            ptrptr = &(*ptrptr)->right;
        } else {
            ptrptr = &(*ptrptr)->left;
        }
    }
    return NULL;
}
status tree_find_close(Tree* tree, size_t key, Node* ans)
{
    if (tree == NULL)
        return ERR;

    Node* node = tree->root;
    Node* closest_l = NULL;
    Node* closest_g = NULL;

    while (node) {
        if (node->key > key) {
            if (closest_g == NULL || closest_g->key > node->key) {
                closest_g = node;
            }
            node = node->left;
        } else if (node->key < key) {
            if (closest_l == NULL || closest_l->key < node->key) {
                closest_l = node;
            }
            node = node->right;
        } else { // key уже в дереве
            Node* t;
            if (node->right) {
                t = node->right;
                while (t->left)
                    t = t->left;
                if (closest_g == NULL || closest_g->key > t->key) {
                    closest_g = t;
                }
            }
            if (node->left) {
                t = node->left;
                while (t->right)
                    t = t->right;
                if (closest_l == NULL || closest_l->key < t->key) {
                    closest_l = t;
                }
            }
            break;
        }
    }
    if (closest_l == NULL || closest_g == NULL) {
        if (closest_l != NULL)
            ans[0] = *closest_l;
        if (closest_g != NULL)
            ans[0] = *closest_g;
        return OK;
    } else if (((closest_g->key - key) > (key - closest_l->key))) {
        ans[0] = *closest_l;
    } else if ((closest_g->key - key) < (key - closest_l->key)) {
        ans[1] = *closest_g;
    } else if ((closest_g->key - key) == (key - closest_l->key)) {
        ans[0] = *closest_l;
        ans[1] = *closest_g;
    }

    return OK;
}
void data_print(Data* data)
{
    while (data != NULL) {
        printf("%lu", data->val);
        if (data->next != NULL)
            printf(", ");
        data = data->next;
    }
}
void data_print_rel(Data* data, size_t rel)
{
    size_t i = 0;
    while (data != NULL) {
        if (rel == i) {
            printf("%lu", data->val);
            return;
        }
        data = data->next;
        i++;
    }
    printf("Release not found!\n");
}
char has_n_decimals(size_t n, size_t x)
{
    if (x == 0)
        return 1;
    size_t dig = 0;
    while (x != 0) {
        dig++;
        x = x / 10;
    }

    return dig == n;
}
status tree_print_traverse(Tree* tree, size_t n)
{
    char print = 0;
    if (tree == NULL)
        return ERR;
    Node* prev = NULL;
    Node* curr = tree->root;
    while (curr) { // КЛП
        Node* next;

        if (prev == curr->parent) {
            if (has_n_decimals(n, curr->key)) {
                node_print(curr);
                printf("\n");
                print = 1;
            }

            if (curr->left != NULL) {
                next = curr->left;
            } else if (curr->right != NULL) {
                next = curr->right;
            } else {
                next = curr->parent;
            }
        } else if (prev == curr->left) {
            next = curr->right ? curr->right : curr->parent;
        } else {
            next = curr->parent;
        }

        prev = curr;
        curr = next;
    }
    if (!print) {
        printf("No values found!\n");
    }
    return OK;
}
void node_print(Node* node)
{
    printf("%lu:(", node->key);
    data_print(node->data);
    printf(") ");
}
status tree_print_cool(Tree* tree)
{
    if (tree == NULL)
        return ERR;
    if (tree->root == NULL) {
        printf("Tree is empty!\n");
        return OK;
    }
    node_print_cool(tree->root, "", 1, 0);
    return OK;
}

#define UGOL "└── "
#define T_OBR "├── "
#define LINE "│   "
#define SPACE "    "
void node_print_cool(Node* node, char* prefix, char root, char last)
{
    if (!node) {
        if (!root)
            printf("%s%s\n", prefix, last ? UGOL : T_OBR);
        return;
    }

    if (root) {
        printf("%lu\n", node->key);
    } else {
        printf("%s%s%lu\n", prefix, last ? UGOL : T_OBR, node->key);
    }

    if (node->left == NULL && node->right == NULL)
        return;

    char* spacer = (root || last) ? SPACE : LINE;
    size_t len = strlen(prefix) + strlen(spacer) + 1;
    char* new_prefix = malloc(len);
    if (new_prefix == NULL) {
        printf("Memory error!\n");
        return;
    }

    strcpy(new_prefix, prefix);
    strcat(new_prefix, spacer);

    if (node->left != NULL && node->right != NULL) {
        node_print_cool(node->left, new_prefix, 0, 0);
        node_print_cool(node->right, new_prefix, 0, 1);
    } else if (node->left != NULL) {
        node_print_cool(node->left, new_prefix, 0, 1);
    } else if (node->right != NULL) {
        node_print_cool(node->right, new_prefix, 0, 1);
    }
    free(new_prefix);
}

status tree_draw(Tree* tree)
{
    if (tree == NULL)
        return ERR;

    FILE* file = fopen("tree.dot", "w");
    if (file == NULL)
        printf("Error writing to tree.dot, can't draw a tree!\n");

    fprintf(file, "digraph Tree {\n");
    fprintf(file, "node [shape=circle];\n");

    Node* prev = NULL;
    Node* curr = tree->root;
    while (curr) { // КЛП
        Node* next;

        if (prev == curr->parent) {
            if (curr->left != NULL)
                fprintf(file, "%lu->%lu\n", curr->key, curr->left->key);
            if (curr->right != NULL)
                fprintf(file, "%lu->%lu\n", curr->key, curr->right->key);
            if (curr->left != NULL) {
                next = curr->left;
            } else if (curr->right != NULL) {
                next = curr->right;
            } else {
                next = curr->parent;
            }
        } else if (prev == curr->left) {
            next = curr->right ? curr->right : curr->parent;
        } else {
            next = curr->parent;
        }

        prev = curr;
        curr = next;
    }

    fprintf(file, "}\n");
    fclose(file);

    system("dot -Tpng tree.dot -o tree.png");
    system("viu tree.png");

    return OK;
}
status tree_print_dop(Tree* tree, FILE* outfile)
{
    char print = 0;
    if (tree == NULL)
        return ERR;
    Node* prev = NULL;

    Node* curr = tree->root;

    while (curr) { //ЛПК
        Node* next;
        if (prev == curr->parent) {
            if (curr->left != NULL) {
                next = curr->left;
            } else if (curr->right != NULL) {
                next = curr->right;
            } else {
                next = curr->parent;
                fprintf(outfile, "%lu:%lu\n", curr->key, curr->data->val);
                print = 1;
            }
        } else if (prev == curr->left) {
            if (curr->right != NULL) {
                next = curr->right;
            } else {
                next = curr->parent;
                fprintf(outfile, "%lu:%lu\n", curr->key, curr->data->val);
                print = 1;
            }
        } else {
            next = curr->parent;
            fprintf(outfile, "%lu:%lu\n", curr->key, curr->data->val);
            print = 1;
        }

        prev = curr;
        curr = next;
    }
    if (!print) {
        printf("No values found!");
    }
    return OK;
}
