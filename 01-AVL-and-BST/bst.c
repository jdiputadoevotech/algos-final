/*
 * bst.c — Binary Search Tree: insert, search, delete, in-order
 * Demo prints each step so you can match it against 03-traces.md.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o bst bst.c
 * Run:   ./bst
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
} Node;

static Node *new_node(int key) {
    Node *n = malloc(sizeof(Node));
    n->key = key;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/* Insert key into the subtree rooted at `root`. Returns the (possibly new) root. */
Node *bst_insert(Node *root, int key) {
    if (root == NULL) {
        printf("  attach %d as new leaf\n", key);
        return new_node(key);
    }

    if (key < root->key) {
        printf("  at %d: %d < %d, go left\n", root->key, key, root->key);
        root->left = bst_insert(root->left, key);
    } else if (key > root->key) {
        printf("  at %d: %d > %d, go right\n", root->key, key, root->key);
        root->right = bst_insert(root->right, key);
    } else {
        printf("  at %d: duplicate, ignore\n", root->key);
    }
    return root;
}

/* Search for `key`. Returns the matching node, or NULL if absent. */
Node *bst_search(Node *root, int key) {
    if (root == NULL) {
        printf("  reached NULL — not found\n");
        return NULL;
    }

    if (key == root->key) {
        printf("  at %d: match!\n", root->key);
        return root;
    }

    if (key < root->key) {
        printf("  at %d: %d < %d, go left\n", root->key, key, root->key);
        return bst_search(root->left, key);
    }

    printf("  at %d: %d > %d, go right\n", root->key, key, root->key);
    return bst_search(root->right, key);
}

/* Smallest node in the subtree (leftmost) — used as the in-order successor. */
static Node *min_node(Node *root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

/* Delete `key` from the subtree. Returns the (possibly new) root of the subtree. */
Node *bst_delete(Node *root, int key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = bst_delete(root->left, key);
        return root;
    }
    if (key > root->key) {
        root->right = bst_delete(root->right, key);
        return root;
    }

    /* Found the node to delete. Three cases: */

    /* Case 1: no left child — replace with right child (which may also be NULL). */
    if (root->left == NULL) {
        printf("  delete %d: no left child, replace with right\n", root->key);
        Node *replacement = root->right;
        free(root);
        return replacement;
    }

    /* Case 2: no right child — replace with left child. */
    if (root->right == NULL) {
        printf("  delete %d: no right child, replace with left\n", root->key);
        Node *replacement = root->left;
        free(root);
        return replacement;
    }

    /* Case 3: two children — copy in-order successor's key here, then delete it. */
    Node *succ = min_node(root->right);
    printf("  delete %d: two children, copy in-order successor %d\n",
           root->key, succ->key);
    root->key = succ->key;
    root->right = bst_delete(root->right, succ->key);
    return root;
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
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(keys) / sizeof(keys[0]);

    printf("=== BST: insert 50, 30, 70, 20, 40, 60, 80 ===\n");
    for (int i = 0; i < n; i++) {
        printf("Insert %d:\n", keys[i]);
        root = bst_insert(root, keys[i]);
    }

    printf("\nIn-order traversal: ");
    inorder(root);
    printf("\n");

    printf("\n=== Search for 40 ===\n");
    bst_search(root, 40);

    printf("\n=== Search for 55 (not present) ===\n");
    bst_search(root, 55);

    printf("\n=== Delete 50 (two-child case) ===\n");
    root = bst_delete(root, 50);
    printf("In-order after delete: ");
    inorder(root);
    printf("\n");

    free_tree(root);
    return 0;
}
