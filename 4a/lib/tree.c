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
    node_free(tree->root);
    free(tree);
}
void node_free(Node* node)
{
    node_free(node->left);
    node_free(node->right);
    data_free(node->data);
    free(node);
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
    size_t key;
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
treestatus tree_insert(Tree* tree, size_t key, size_t val)
{
    if (tree == NULL)
        return ERR;
    Node** ptrptr = &tree->root;
    Node* parent = NULL;
    while (*ptrptr != NULL) {
        parent = *ptrptr;
        if ((*ptrptr)->key == key) {
            Data* data;
            for (data = (*ptrptr)->data; data != NULL; data = data->next)
                ;
            data->next = calloc(1, sizeof(Data));
            if (data->next == NULL)
                return ERR_MEM;
            data->next->val = val;
            return OK;
        } else if (key > (*ptrptr)->key) {
            *ptrptr = (*ptrptr)->right;
        } else {
            *ptrptr = (*ptrptr)->left;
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
treestatus data_delete_rel(Data** ptrptr, size_t rel)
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
treestatus tree_delete(Tree* tree, size_t key, size_t rel, char all)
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

            free(node);
            data_free(node->data);
            node->key = successor->key;

            Node** ptrptr = successor->parent->left == successor ?
                                &successor->parent->left :
                                &successor->parent->right;
            *ptrptr = successor->right;
            if (successor->right != NULL)
                successor->right->parent = successor->parent;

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
    Node* ans = calloc(2, sizeof(Data));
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
treestatus tree_print(Tree*)
{
}
treestatus tree_print_cool(Tree*);
treestatus tree_draw(Tree*);
