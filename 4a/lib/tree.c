#include "tree.h"
#include "stack.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

Tree* tree_new()
{
    return calloc(1, sizeof(Tree));
}
void tree_free(Tree* tree)
{
    Node* node = tree->root;
    Stack* stack = stack_new();
    if (node == NULL || stack == NULL)
        return;

    while (node != NULL || stack_peek(stack) != NULL) {
        while (node != NULL) {
            stack_push(stack, node);
            node = node->left;
        }
        node = stack_pop(stack);

        Node* t = node->right;
        data_free(node->data);
        free(node);

        node = t;
    }
    free(tree);
    stack_free(stack, 0);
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
        if (endptr == line || (*endptr != '\0') || (!isdigit(line[0]))) {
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
    if (counter % 2 != 0) {
        tree_free(tree);
        return NULL;
    }
    return tree;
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
            free(node);
            return OK;
        }
    } else {
        return data_delete_rel(&node->data, rel);
    }
}
Node* tree_find(Tree* tree, size_t key)
{
    if (tree == NULL)
        return NULL;
    Node** ptrptr = &tree->root;

    while (*ptrptr != NULL) {
        if ((*ptrptr)->key == key) {
            return (*ptrptr);
        } else if (key > (*ptrptr)->key) {
            *ptrptr = (*ptrptr)->right;
        } else {
            *ptrptr = (*ptrptr)->left;
        }
    }
    return NULL;
}
Node* tree_find_close(Tree* tree, size_t key)
{
    if (tree == NULL)
        return NULL;
    Node* ans = calloc(2, sizeof(Node));
    if (ans == NULL)
        return NULL;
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
            if (closest_l == NULL || closest_g->key < node->key) {
                closest_l = node;
            }
            node = node->right;
        }
    }

    if ((closest_g == NULL || closest_l == NULL) ||
        (closest_g->key - key) == (key - closest_l->key)) {
        ans[0] = *closest_l;
        ans[1] = *closest_g;
    } else if (closest_g == NULL ||
               (closest_g->key - key) > (key - closest_l->key)) {
        ans[0] = *closest_l;
    } else if (closest_l == NULL ||
               (closest_g->key - key) < (key - closest_l->key)) {
        ans[1] = *closest_g;
    }

    return ans;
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
status tree_print(Tree* tree)
{
    Node* node = tree->root;
    Stack* stack = stack_new();
    if (node == NULL || stack == NULL)
        return ERR;

    while (node != NULL || stack_peek(stack) != NULL) {
        while (node != NULL) {
            stack_push(stack, node);
            node = node->left;
        }
        node = stack_pop(stack);
        printf("%lu-(", node->key);
        data_print(node->data);
        printf(") ");

        node = node->right;
    }

    stack_free(stack, 0);
    return ERR;
}
status tree_print_cool(Tree*);
status tree_draw(Tree*);
