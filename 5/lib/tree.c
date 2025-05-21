#include "tree.h"
#include "misc.h"
#include <stdio.h>
#include <string.h>

Tree* tree_new()
{
    return calloc(1, sizeof(Tree));
}

void node_free(tree_node* node)
{
    if (node) {
        node_free(node->left);
        node_free(node->right);
        free(node);
    }
}

void tree_free(Tree* tree)
{
    if (tree == NULL)
        return;
    node_free(tree->root);
    free(tree);
}

size_t get_height(tree_node* node)
{
    return node ? node->height : 0;
}

int get_balance(tree_node* node)
{
    if (!node)
        return 0;
    return (int)get_height(node->left) - (int)get_height(node->right);
}

int max(int a, int b)
{
    return a > b ? a : b;
}

tree_node* right_rotate(tree_node* y)
{
    tree_node* x = y->left;
    tree_node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(get_height(y->left), get_height(y->right)) + 1;
    x->height = max(get_height(x->left), get_height(x->right)) + 1;

    return x;
}

tree_node* left_rotate(tree_node* x)
{
    tree_node* y = x->right;
    tree_node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(get_height(x->left), get_height(x->right)) + 1;
    y->height = max(get_height(y->left), get_height(y->right)) + 1;

    return y;
}

tree_node* node_insert(tree_node* node, size_t key, size_t val)
{
    if (!node) {
        tree_node* new = calloc(1, sizeof(tree_node));
        if (!new)
            return NULL;
        new->data = val;
        new->key = key;
        new->height = 1;
        return new;
    }

    // allow duplicates: insert equal keys into right subtree
    if (key < node->key)
        node->left = node_insert(node->left, key, val);
    else
        node->right = node_insert(node->right, key, val);

    node->height = max(get_height(node->left), get_height(node->right)) + 1;
    int balance = get_balance(node);

    // Left Left Case
    if (balance > 1 && key < node->left->key)
        return right_rotate(node);

    // Right Right Case
    if (balance < -1 && key >= node->right->key)
        return left_rotate(node);

    // Left Right Case
    if (balance > 1 && key >= node->left->key) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    // Right Left Case
    if (balance < -1 && key < node->right->key) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

status tree_insert(Tree* tree, size_t key, size_t val)
{
    if (!tree)
        return ERR;
    // no duplicate check: allow multiple identical keys
    tree->root = node_insert(tree->root, key, val);
    return tree->root ? OK : ERR_MEM;
}

tree_node* next_node(tree_node* node)
{
    tree_node* curr = node->right;
    while (curr && curr->left)
        curr = curr->left;
    return curr;
}

tree_node* node_delete(tree_node* root, size_t key)
{
    if (!root)
        return root;

    if (key < root->key)
        root->left = node_delete(root->left, key);
    else if (key > root->key)
        root->right = node_delete(root->right, key);
    else {
        // found a node with matching key: delete this one
        if (!root->left || !root->right) {
            tree_node* temp = root->left ? root->left : root->right;
            if (!temp) {
                free(root);
                return NULL;
            } else {
                *root = *temp;
                free(temp);
                return root;
            }
        } else {
            tree_node* succ = next_node(root);
            root->key = succ->key;
            root->data = succ->data;
            // delete successor instance
            root->right = node_delete(root->right, succ->key);
        }
    }

    root->height = max(get_height(root->left), get_height(root->right)) + 1;
    int balance = get_balance(root);

    // Balancing
    if (balance > 1 && get_balance(root->left) >= 0)
        return right_rotate(root);
    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }
    if (balance < -1 && get_balance(root->right) <= 0)
        return left_rotate(root);
    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }

    return root;
}

status tree_delete(Tree* tree, size_t key)
{
    if (!tree || !tree->root)
        return ERR_NOT_FOUND;
    tree->root = node_delete(tree->root, key);
    return OK;
}

tree_node* tree_find(Tree* tree, size_t key)
{
    tree_node* curr = tree ? tree->root : NULL;
    while (curr) {
        if (key == curr->key)
            return curr;
        else if (key < curr->key)
            curr = curr->left;
        else
            curr = curr->right;
    }
    return NULL;
}

tree_node* tree_find_min(Tree* tree)
{
    tree_node* curr = tree ? tree->root : NULL;
    while (curr && curr->left)
        curr = curr->left;
    return curr;
}
tree_node* node_delete_exact(tree_node* root, size_t key, size_t val)
{
    if (!root)
        return NULL;

    if (key < root->key) {
        root->left = node_delete_exact(root->left, key, val);
    } else if (key > root->key) {
        root->right = node_delete_exact(root->right, key, val);
    } else {
        // key matches – check value
        if (root->data == val) {
            // Found exact match
            if (!root->left || !root->right) {
                tree_node* temp = root->left ? root->left : root->right;
                free(root);
                return temp;
            } else {
                tree_node* succ = next_node(root);
                root->key = succ->key;
                root->data = succ->data;
                root->right =
                    node_delete_exact(root->right, succ->key, succ->data);
            }
        } else {
            // Look in both subtrees, since duplicate keys can be anywhere
            root->left = node_delete_exact(root->left, key, val);
            root->right = node_delete_exact(root->right, key, val);
        }
    }

    // Balance
    root->height = max(get_height(root->left), get_height(root->right)) + 1;
    int balance = get_balance(root);

    if (balance > 1 && get_balance(root->left) >= 0)
        return right_rotate(root);
    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }
    if (balance < -1 && get_balance(root->right) <= 0)
        return left_rotate(root);
    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }

    return root;
}

status tree_delete_exact(Tree* tree, size_t key, size_t val)
{
    if (!tree || !tree->root)
        return ERR_NOT_FOUND;

    tree->root = node_delete_exact(tree->root, key, val);
    return OK;
}
