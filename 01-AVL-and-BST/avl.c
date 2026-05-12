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

static void update_height(Node *n) {
    n->height = 1 + max_i(height(n->left), height(n->right));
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

    update_height(y);
    update_height(x);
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

    update_height(x);
    update_height(y);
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
        /* Duplicate key — no-op. */
        return node;
    }

    update_height(node);
    int balance = balance_factor(node);
    printf("  at %d: height=%d, BF=%d\n", node->key, node->height, balance);

    /* Four imbalance cases */

    /* LL: heavy on the left, new key went into left's left subtree. */
    if (balance > 1 && key < node->left->key) {
        return rotate_right(node);
    }

    /* RR: heavy on the right, new key went into right's right subtree. */
    if (balance < -1 && key > node->right->key) {
        return rotate_left(node);
    }

    /* LR: heavy on the left, but new key went into left's right subtree. */
    if (balance > 1 && key > node->left->key) {
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

    /* RL: heavy on the right, but new key went into right's left subtree. */
    if (balance < -1 && key < node->right->key) {
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    /* Already balanced. */
    return node;
}

static Node *min_node(Node *n) {
    while (n != NULL && n->left != NULL) {
        n = n->left;
    }
    return n;
}

Node *avl_delete(Node *root, int key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = avl_delete(root->left, key);
    } else if (key > root->key) {
        root->right = avl_delete(root->right, key);
    } else {
        /* Node found — splice it out. */
        if (root->left == NULL || root->right == NULL) {
            Node *child = (root->left != NULL) ? root->left : root->right;
            free(root);
            return child;
        }

        /* Two children: copy in-order successor's key, then delete it. */
        Node *succ = min_node(root->right);
        root->key = succ->key;
        root->right = avl_delete(root->right, succ->key);
    }

    update_height(root);
    int balance = balance_factor(root);

    /* LL */
    if (balance > 1 && balance_factor(root->left) >= 0) {
        return rotate_right(root);
    }
    /* LR */
    if (balance > 1 && balance_factor(root->left) < 0) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    /* RR */
    if (balance < -1 && balance_factor(root->right) <= 0) {
        return rotate_left(root);
    }
    /* RL */
    if (balance < -1 && balance_factor(root->right) > 0) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }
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

/* Pretty-print (rotated 90°: right subtree on top). */
static void show(Node *root, int depth) {
    if (root == NULL) {
        return;
    }
    show(root->right, depth + 1);
    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    printf("%d(h=%d)\n", root->key, root->height);
    show(root->left, depth + 1);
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
