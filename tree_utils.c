#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "errors.h"
#include "tree_utils.h"

int is_valid_key(const char *key) {
    size_t len;
    size_t i;

    if (key == NULL || key[0] == '\0') {
        return 0;
    }

    len = strlen(key);
    if (len >= TREE_KEY_SIZE) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        if ((key[i] < 'A' || key[i] > 'Z') && (key[i] < 'a' || key[i] > 'z')) {
            return 0;
        }
    }

    return 1;
}

static int node_height(const Node *node) {
    return (node == NULL) ? 0 : node->height;
}

static void update_tree_height(Tree *tree) {
    if (tree == NULL) {
        return;
    }
    tree->height = node_height(tree->root);
}

static void update_height(Node *node) {
    int left_height;
    int right_height;

    if (node == NULL) {
        return;
    }

    left_height = node_height(node->left);
    right_height = node_height(node->right);
    node->height = (left_height > right_height ? left_height : right_height) + 1;
}

static int get_balance(const Node *node) {
    if (node == NULL) {
        return 0;
    }
    return node_height(node->left) - node_height(node->right);
}

static void replace_child(Tree *tree, Node *parent, Node *old_child, Node *new_child) {
    if (parent == NULL) {
        tree->root = new_child;
    } else if (parent->left == old_child) {
        parent->left = new_child;
    } else {
        parent->right = new_child;
    }

    if (new_child != NULL) {
        new_child->parent = parent;
    }
}

static Node *rotate_left(Tree *tree, Node *node) {
    Node *pivot;

    pivot = node->right;
    node->right = pivot->left;
    if (pivot->left != NULL) {
        pivot->left->parent = node;
    }

    pivot->left = node;
    pivot->parent = node->parent;
    replace_child(tree, node->parent, node, pivot);
    node->parent = pivot;

    update_height(node);
    update_height(pivot);
    return pivot;
}

static Node *rotate_right(Tree *tree, Node *node) {
    Node *pivot;

    pivot = node->left;
    node->left = pivot->right;
    if (pivot->right != NULL) {
        pivot->right->parent = node;
    }

    pivot->right = node;
    pivot->parent = node->parent;
    replace_child(tree, node->parent, node, pivot);
    node->parent = pivot;

    update_height(node);
    update_height(pivot);
    return pivot;
}

static Node *balance_node(Tree *tree, Node *node) {
    int balance;

    if (node == NULL) {
        return NULL;
    }

    update_height(node);
    balance = get_balance(node);

    if (balance > 1) {
        if (get_balance(node->left) < 0) {
            rotate_left(tree, node->left);
        }
        return rotate_right(tree, node);
    }

    if (balance < -1) {
        if (get_balance(node->right) > 0) {
            rotate_right(tree, node->right);
        }
        return rotate_left(tree, node);
    }

    return node;
}

static void rebalance_tree(Tree *tree, Node *node) {
    Node *current;

    current = node;
    while (current != NULL) {
        current = balance_node(tree, current);
        current = current->parent;
    }
}

static Node *find_min(Node *node) {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }
    return node;
}

static Node *find_node(const Tree *tree, const char *key) {
    Node *current;
    int result;

    if (tree == NULL || !is_valid_key(key)) {
        return NULL;
    }

    current = tree->root;
    while (current != NULL) {
        result = tree->compare(key, current->key);
        if (result == 0) {
            return current;
        }
        current = (result > 0) ? current->right : current->left;
    }

    return NULL;
}

int init_tree(Tree *tree, int (*compare)(const char *left, const char *right)) {
    if (tree == NULL || compare == NULL) {
        return ALLOCATION_MEMORY_ERROR;
    }

    tree->root = NULL;
    tree->height = 0;
    tree->compare = compare;
    return 0;
}

int insert_node(Tree *tree, const char *key, double value){
    Node *current = tree->root;
    Node *parent = NULL;
    int result;

    if (tree == NULL || !is_valid_key(key)) {
        return 1;
    }

    while (current != NULL) {
        parent = current;
        result = tree->compare(key, current->key);
        if (result == 0){
            return 2;
        } else if (result > 0){
            current = current->right;
        } else if (result < 0) {
            current = current->left;
        }
    }
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL){
        return 1;
    }
    new_node->parent = parent;
    strcpy(new_node->key, key);
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->height = 1;
    if (parent == NULL) {
        tree->root = new_node;
    } else {
        if (tree->compare(key, parent->key) > 0) {
            parent->right = new_node;
        } else {
            parent->left = new_node;
        }
    }
    rebalance_tree(tree, parent);
    update_tree_height(tree);
    return 0;
}

void print_tree(const Node *root, int level){
    if (root == NULL) {
        return;
    }
    print_tree(root->right, level + 1);
    printf("%*s", level * 4, "");
    printf("%s: %.6f\n", root->key, root->value);
    print_tree(root->left, level + 1);
}

int find_value(const Tree *tree, const char *key, double *value) {
    Node *node;

    if (value == NULL) {
        return 1;
    }

    node = find_node(tree, key);
    if (node == NULL) {
        return 1;
    }

    *value = node->value;
    return 0;
}

int delete_node(Tree *tree, const char *key){
    Node *current;
    Node *rebalance_from = NULL;

    if (tree == NULL || !is_valid_key(key)) {
        return 1;
    }

    current = find_node(tree, key);
    if (current == NULL) return 1;

    if (current->left == NULL || current->right == NULL) {
        Node *child = (current->left != NULL) ? current->left : current->right;

        rebalance_from = current->parent;
        replace_child(tree, current->parent, current, child);
        if (rebalance_from == NULL) {
            rebalance_from = tree->root;
        }
    } else {
        Node *swap = find_min(current->right);

        if (swap->parent != current) {
            rebalance_from = swap->parent;
            replace_child(tree, swap->parent, swap, swap->right);
            swap->right = current->right;
            swap->right->parent = swap;
        } else {
            rebalance_from = swap;
        }

        replace_child(tree, current->parent, current, swap);
        swap->left = current->left;
        swap->left->parent = swap;
        if (swap->parent != current) {
            swap->right = current->right;
        }
        update_height(swap);
    }

    free(current);
    rebalance_tree(tree, rebalance_from);
    update_tree_height(tree);
    return 0;
}

void get_depth(const Node *root, size_t current_depth, size_t *depth){

    if (root->left == NULL && root->right == NULL) {
        if (current_depth > *depth) {
            *depth = current_depth;
        }
        return;
    }

    if (root->left != NULL){
        get_depth(root->left, current_depth+1, depth);
    }
    if (root->right != NULL){
        get_depth(root->right, current_depth+1, depth);
    }
}

void destroy_root(Node *root) {
    if (root == NULL) {
        return;
    }
    destroy_root(root->left);
    destroy_root(root->right);

    free(root);
    return;
}

void destroy_tree(Tree *tree){
    if (tree == NULL) {
        return;
    }
    destroy_root(tree->root);
    tree->root = NULL;
    tree->height = 0;
    return;
}
