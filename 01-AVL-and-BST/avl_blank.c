/*
 * avl_blank.c — fill-in-the-blank version of avl.c
 *
 * Your task: implement rotate_left, rotate_right, and avl_insert.
 * (Deletion is omitted in this drill version — focus on the rotations.)
 *
 * Build: gcc -Wall -Wextra -std=c11 -o avl_blank avl_blank.c
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

static int max_i(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

static int height(Node *n) {
    if (n == NULL) {
        return 0;
    }
    return n->height;
}

static int balance_factor(Node *n) {
    if (n == NULL) {
        return 0;
    }
    return height(n->left) - height(n->right);
}

static Node *new_node(int key) {
    Node *n = malloc(sizeof(Node));
    n->key = key;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/* TODO: implement a right rotation at y.
 * Return the new subtree root after the rotation.
 * Don't forget to update heights of the two affected nodes. */
static Node *rotate_right(Node *y) {
    (void)y;
    /* TODO */
    return NULL;
}

/* TODO: implement a left rotation at x.
 * Return the new subtree root. Update heights. */
static Node *rotate_left(Node *x) {
    (void)x;
    /* TODO */
    return NULL;
}

/* TODO: AVL insert.
 *   1. BST insert recursively.
 *   2. Update node->height.
 *   3. Compute balance factor; if |BF| > 1, identify LL/LR/RR/RL and rotate.
 *   4. Return the (possibly new) subtree root. */
Node *avl_insert(Node *node, int key) {
    (void)node;
    (void)key;
    (void)max_i;
    (void)height;
    (void)balance_factor;
    (void)new_node;
    (void)rotate_left;
    (void)rotate_right;
    /* TODO */
    return NULL;
}

void inorder(Node *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void free_tree(Node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int keys[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        root = avl_insert(root, keys[i]);
    }

    printf("In-order: ");
    inorder(root);
    printf("\n");
    printf("Expected: 10 20 25 30 40 50\n");
    printf("Expected root after these inserts: 30\n");
    if (root != NULL) {
        printf("Actual   root: %d\n", root->key);
    }

    free_tree(root);
    return 0;
}
