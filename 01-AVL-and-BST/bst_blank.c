/*
 * bst_blank.c — fill-in-the-blank version of bst.c
 *
 * Your task: implement bst_insert, bst_search, bst_delete from scratch.
 * The struct, main(), in-order walk, and free helper are kept.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o bst_blank bst_blank.c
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

/* TODO: Insert key into BST rooted at `root`. Return new root. */
Node *bst_insert(Node *root, int key) {
    (void)root;
    (void)key;
    /* TODO: implement */
    return NULL;
}

/* TODO: Search for key; return node or NULL. */
Node *bst_search(Node *root, int key) {
    (void)root;
    (void)key;
    /* TODO: implement */
    return NULL;
}

static Node *min_node(Node *root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

/* TODO: Delete key. Handle all three cases (leaf, one child, two children). */
Node *bst_delete(Node *root, int key) {
    (void)root;
    (void)key;
    (void)min_node;
    /* TODO: implement */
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
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        root = bst_insert(root, keys[i]);
    }

    printf("In-order: ");
    inorder(root);
    printf("\n");
    printf("Expected: 20 30 40 50 60 70 80\n");

    Node *found = bst_search(root, 40);
    printf("Search 40: %s\n", found ? "found" : "NOT found");
    Node *miss = bst_search(root, 55);
    printf("Search 55: %s\n", miss ? "found" : "NOT found");

    root = bst_delete(root, 50);
    printf("After delete 50: ");
    inorder(root);
    printf("\n");
    printf("Expected: 20 30 40 60 70 80\n");

    free_tree(root);
    return 0;
}
