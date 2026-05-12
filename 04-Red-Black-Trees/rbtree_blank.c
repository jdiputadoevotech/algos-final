/*
 * rbtree_blank.c — fill-in-the-blank Red-Black Tree.
 *
 * Your task: implement left_rotate, right_rotate, and insert_fixup.
 * (rb_insert wires the BST insert + calls insert_fixup.)
 *
 * Build: gcc -Wall -Wextra -std=c11 -o rbtree_blank rbtree_blank.c
 */
#include <stdio.h>
#include <stdlib.h>

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int key;
    Color color;
    struct Node *left, *right, *parent;
} Node;

typedef struct {
    Node *root;
    Node *nil;
} RBTree;

RBTree *rb_new(void) {
    RBTree *t = malloc(sizeof(RBTree));
    t->nil = malloc(sizeof(Node));
    t->nil->color = BLACK;
    t->nil->left = t->nil->right = t->nil->parent = t->nil;
    t->root = t->nil;
    return t;
}

/* TODO: standard left rotate (z's right child becomes the new subtree root). */
static void left_rotate(RBTree *t, Node *x) {
    (void)t; (void)x;
}

/* TODO: standard right rotate. */
static void right_rotate(RBTree *t, Node *y) {
    (void)t; (void)y;
}

/* TODO: insert_fixup — restore RB properties after BST insert. Handle:
 *   - Case 1: uncle RED → recolor, move z up to grandparent
 *   - Case 2: uncle BLACK, z is inside → rotate at parent (to convert to Case 3)
 *   - Case 3: uncle BLACK, z is outside → recolor parent/grandparent, rotate at grandparent
 *   - Mirror both sides (parent is left child vs right child of grandparent).
 *   - End by coloring root BLACK. */
static void insert_fixup(RBTree *t, Node *z) {
    (void)t; (void)z;
    (void)left_rotate; (void)right_rotate;
}

void rb_insert(RBTree *t, int key) {
    Node *z = malloc(sizeof(Node));
    z->key = key;
    z->left = z->right = z->parent = t->nil;
    z->color = RED;

    Node *y = t->nil;
    Node *x = t->root;
    while (x != t->nil) {
        y = x;
        x = (key < x->key) ? x->left : x->right;
    }
    z->parent = y;
    if (y == t->nil)       t->root = z;
    else if (key < y->key) y->left = z;
    else                   y->right = z;

    insert_fixup(t, z);
}

static void inorder(RBTree *t, Node *x) {
    if (x == t->nil) return;
    inorder(t, x->left);
    printf("%d[%s] ", x->key, x->color == RED ? "R" : "B");
    inorder(t, x->right);
}

int main(void) {
    RBTree *t = rb_new();
    int keys[] = {10, 20, 30, 15, 25};
    for (int i = 0; i < 5; i++) rb_insert(t, keys[i]);
    printf("In-order: ");
    inorder(t, t->root);
    printf("\nExpected (sorted): 10 15 20 25 30 (each with R/B annotations)\n");
    printf("After inserting 10,20,30,15,25 root key should be 20.\n");
    if (t->root != t->nil) printf("Actual root: %d\n", t->root->key);
    return 0;
}
