/*
 * rbtree.c — Red-Black Tree: insert with full fix-up, search, in-order.
 *           Uses a single shared NIL sentinel (CLRS-style).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o rbtree rbtree.c
 * Run:   ./rbtree
 */
#include <stdio.h>
#include <stdlib.h>

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int key;
    Color color;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
} Node;

typedef struct {
    Node *root;
    Node *nil; /* shared sentinel: color = BLACK */
} RBTree;

static const char *col(Color c) {
    if (c == RED) {
        return "R";
    }
    return "B";
}

RBTree *rb_new(void) {
    RBTree *t = malloc(sizeof(RBTree));
    t->nil = malloc(sizeof(Node));
    t->nil->color = BLACK;
    t->nil->left = t->nil;
    t->nil->right = t->nil;
    t->nil->parent = t->nil;
    t->nil->key = -1;
    t->root = t->nil;
    return t;
}

/* Left rotate around x: x's right child moves up to become the subtree root. */
static void left_rotate(RBTree *t, Node *x) {
    printf("  LEFT-ROTATE at %d\n", x->key);
    Node *y = x->right;

    /* Move y's left subtree to be x's right subtree. */
    x->right = y->left;
    if (y->left != t->nil) {
        y->left->parent = x;
    }

    /* Connect y to x's parent. */
    y->parent = x->parent;
    if (x->parent == t->nil) {
        t->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    /* Put x on y's left. */
    y->left = x;
    x->parent = y;
}

/* Right rotate around y: y's left child moves up to become the subtree root. */
static void right_rotate(RBTree *t, Node *y) {
    printf("  RIGHT-ROTATE at %d\n", y->key);
    Node *x = y->left;

    y->left = x->right;
    if (x->right != t->nil) {
        x->right->parent = y;
    }

    x->parent = y->parent;
    if (y->parent == t->nil) {
        t->root = x;
    } else if (y == y->parent->right) {
        y->parent->right = x;
    } else {
        y->parent->left = x;
    }

    x->right = y;
    y->parent = x;
}

/* Restore RB properties after a BST insert. */
static void insert_fixup(RBTree *t, Node *z) {
    while (z->parent->color == RED) {
        /* z's grandparent exists because z->parent is RED (so not root). */
        Node *grandparent = z->parent->parent;

        if (z->parent == grandparent->left) {
            /* === Parent is a LEFT child of grandparent === */
            Node *uncle = grandparent->right;

            if (uncle->color == RED) {
                /* Case 1: uncle is RED — recolor and move up. */
                printf("  Fix-up: Case 1 (uncle red). Recolor.\n");
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            } else {
                if (z == z->parent->right) {
                    /* Case 2: z is the "inside" grandchild — rotate to convert to Case 3. */
                    printf("  Fix-up: Case 2 (inside). Pre-rotate.\n");
                    z = z->parent;
                    left_rotate(t, z);
                }
                /* Case 3: z is the "outside" grandchild — recolor + rotate. */
                printf("  Fix-up: Case 3 (outside). Recolor + rotate.\n");
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(t, z->parent->parent);
            }
        } else {
            /* === Mirror: parent is a RIGHT child of grandparent === */
            Node *uncle = grandparent->left;

            if (uncle->color == RED) {
                printf("  Fix-up: Case 1' (uncle red). Recolor.\n");
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                z = grandparent;
            } else {
                if (z == z->parent->left) {
                    printf("  Fix-up: Case 2' (inside). Pre-rotate.\n");
                    z = z->parent;
                    right_rotate(t, z);
                }
                printf("  Fix-up: Case 3' (outside). Recolor + rotate.\n");
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(t, z->parent->parent);
            }
        }
    }

    /* Property 2: root must be black. */
    t->root->color = BLACK;
}

void rb_insert(RBTree *t, int key) {
    printf("Insert %d:\n", key);

    /* Build the new node — start RED so we don't disturb black-height. */
    Node *z = malloc(sizeof(Node));
    z->key = key;
    z->left = t->nil;
    z->right = t->nil;
    z->parent = t->nil;
    z->color = RED;

    /* Standard BST descent to find z's parent. */
    Node *parent = t->nil;
    Node *cur = t->root;
    while (cur != t->nil) {
        parent = cur;
        if (key < cur->key) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    /* Attach z under `parent`. */
    z->parent = parent;
    if (parent == t->nil) {
        t->root = z;
    } else if (key < parent->key) {
        parent->left = z;
    } else {
        parent->right = z;
    }

    insert_fixup(t, z);
}

Node *rb_search(RBTree *t, int key) {
    Node *x = t->root;
    while (x != t->nil && x->key != key) {
        if (key < x->key) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return x;
}

static void inorder(RBTree *t, Node *x) {
    if (x == t->nil) {
        return;
    }
    inorder(t, x->left);
    printf("%d[%s] ", x->key, col(x->color));
    inorder(t, x->right);
}

static void show(RBTree *t, Node *x, int depth) {
    if (x == t->nil) {
        return;
    }
    show(t, x->right, depth + 1);
    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    printf("%d[%s]\n", x->key, col(x->color));
    show(t, x->left, depth + 1);
}

int main(void) {
    RBTree *t = rb_new();
    int keys[] = {10, 20, 30, 15, 25, 5, 1};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        rb_insert(t, keys[i]);
        printf("Tree (rotated 90°):\n");
        show(t, t->root, 0);
        printf("\n");
    }

    printf("In-order with colors: ");
    inorder(t, t->root);
    printf("\n");

    Node *found = rb_search(t, 25);
    printf("Search 25: %s\n", (found != t->nil) ? "found" : "NOT found");

    Node *miss = rb_search(t, 99);
    printf("Search 99: %s\n", (miss != t->nil) ? "found" : "NOT found");

    /* Note: free omitted for brevity (process exit reclaims). */
    return 0;
}
