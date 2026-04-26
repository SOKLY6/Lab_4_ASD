#ifndef TREE_UTILS_H
#define TREE_UTILS_H

#include <stddef.h>

#define TREE_KEY_SIZE 7

typedef struct Node{
    struct Node *parent;
    char key[TREE_KEY_SIZE];
    double value;
    struct Node *left;
    struct Node *right;
    int height;
} Node;

typedef struct Tree{
    Node *root;
    int height;
    int (*compare)(const char *left, const char *right);
} Tree;

int init_tree(Tree *tree, int (*compare)(const char *left, const char *right));
int is_valid_key(const char *key);
int insert_node(Tree *tree, const char *key, double value);
int find_value(const Tree *tree, const char *key, double *value);
void print_tree(const Node *root, int level);
int delete_node(Tree *tree, const char *key);
void get_depth(const Node *root, size_t current_depth, size_t *depth);
void destroy_root(Node *root);
void destroy_tree(Tree *tree);

#endif
