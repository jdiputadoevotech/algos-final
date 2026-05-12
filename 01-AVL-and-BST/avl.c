/*
 * avl.c — AVL Tree: insert with rotations, in-order, delete.
 * Demo matches the trace in 03-traces.md (insert 10, 20, 30, 40, 50, 25).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o avl avl.c
 * Run:   ./avl
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int height;
    struct Node *left, *right;
} Node;

static int max_i(int a, int b) { return a > b ? a : b; }
static int height(Node *n) { return n ? n->height : 0; }
static int bf(Node *n) { return n ? height(n->left) - height(n->right) : 0; }

static Node *new_node(int key) {
    Node *n = malloc(sizeof(Node));
    n->key = key;
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

/*       y                x
 *      / \              / \
 *     x   C    -->     A   y
 *    / \                  / \
 *   A   B                B   C
 */
static Node *rotate_right(Node *y) {
    printf("  ROTATE RIGHT at %d\n", y->key);
    Node *x = y->left;
    Node *B = x->right;
    x->right = y;
    y->left = B;
    y->height = 1 + max_i(height(y->left), height(y->right));
    x->height = 1 + max_i(height(x->left), height(x->right));
    return x;
}

/*    x                     y
 *   / \                   / \
 *  A   y       -->       x   C
 *     / \               / \
 *    B   C             A   B
 */
static Node *rotate_left(Node *x) {
    printf("  ROTATE LEFT at %d\n", x->key);
    Node *y = x->right;
    Node *B = y->left;
    y->left = x;
    x->right = B;
    x->height = 1 + max_i(height(x->left), height(x->right));
    y->height = 1 + max_i(height(y->left), height(y->right));
    return y;
}

Node *avl_insert(Node *node, int key) {
    if (node == NULL) {
        printf("  attach %d as new leaf\n", key);
        return new_node(key);
    }
    if (key < node->key) {
        printf("  at %d: %d < %d, go left\n", node->key, key, node->key);
        node->left = avl_insert(node->left, key);
    } else if (key > node->key) {
        printf("  at %d: %d > %d, go right\n", node->key, key, node->key);
        node->right = avl_insert(node->right, key);
    } else {
        return node; /* duplicate: no-op */
    }

    node->height = 1 + max_i(height(node->left), height(node->right));
    int balance = bf(node);
    printf("  at %d: height=%d, BF=%d\n", node->key, node->height, balance);

    /* Four imbalance cases */
    if (balance > 1 && key < node->left->key) {
        /* LL */
        return rotate_right(node);
    }
    if (balance < -1 && key > node->right->key) {
        /* RR */
        return rotate_left(node);
    }
    if (balance > 1 && key > node->left->key) {
        /* LR */
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    if (balance < -1 && key < node->right->key) {
        /* RL */
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }
    return node;
}

static Node *min_node(Node *n) {
    while (n && n->left) n = n->left;
    return n;
}

Node *avl_delete(Node *root, int key) {
    if (root == NULL) return NULL;
    if (key < root->key) root->left = avl_delete(root->left, key);
    else if (key > root->key) root->right = avl_delete(root->right, key);
    else {
        if (root->left == NULL || root->right == NULL) {
            Node *child = root->left ? root->left : root->right;
            free(root);
            return child;
        }
        Node *succ = min_node(root->right);
        root->key = succ->key;
        root->right = avl_delete(root->right, succ->key);
    }
    root->height = 1 + max_i(height(root->left), height(root->right));
    int balance = bf(root);

    if (balance > 1 && bf(root->left) >= 0)  return rotate_right(root);                 /* LL */
    if (balance > 1 && bf(root->left) <  0)  { root->left = rotate_left(root->left); return rotate_right(root); } /* LR */
    if (balance < -1 && bf(root->right) <= 0) return rotate_left(root);                 /* RR */
    if (balance < -1 && bf(root->right) >  0) { root->right = rotate_right(root->right); return rotate_left(root); } /* RL */
    return root;
}

void inorder(Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

/* Pretty-print (rotated 90°: right subtree on top). */
static void show(Node *root, int depth) {
    if (root == NULL) return;
    show(root->right, depth + 1);
    for (int i = 0; i < depth; i++) printf("    ");
    printf("%d(h=%d)\n", root->key, root->height);
    show(root->left, depth + 1);
}

void free_tree(Node *root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int keys[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(keys) / sizeof(keys[0]);

    printf("=== AVL: insert 10, 20, 30, 40, 50, 25 ===\n");
    for (int i = 0; i < n; i++) {
        printf("Insert %d:\n", keys[i]);
        root = avl_insert(root, keys[i]);
        printf("Tree (rotated 90°):\n");
        show(root, 0);
        printf("\n");
    }

    printf("In-order: ");
    inorder(root);
    printf("\n");

    printf("\n=== Delete 40 ===\n");
    root = avl_delete(root, 40);
    show(root, 0);
    printf("In-order: ");
    inorder(root);
    printf("\n");

    free_tree(root);
    return 0;
}
