/*
 * btree.c — B-Tree (CLRS-style) with insert and search.
 *           Minimum degree t = 2  (so a node has 1..3 keys, 2..4 children).
 *           Deletion code omitted for clarity — see the notes for the algorithm.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o btree btree.c
 * Run:   ./btree
 */
#include <stdio.h>
#include <stdlib.h>

#define T 2                  /* minimum degree */
#define MAX_KEYS (2 * T - 1) /* = 3 */
#define MAX_CH   (2 * T)     /* = 4 */

typedef struct Node {
    int n;                       /* current number of keys */
    int leaf;                    /* 1 if leaf */
    int keys[MAX_KEYS];
    struct Node *c[MAX_CH];
} Node;

static Node *new_node(int leaf) {
    Node *x = calloc(1, sizeof(Node));
    x->leaf = leaf;
    x->n = 0;
    return x;
}

/* Split x->c[i] (which is full) into two and pull median into x. */
static void split_child(Node *x, int i) {
    Node *y = x->c[i];
    Node *z = new_node(y->leaf);
    z->n = T - 1;
    for (int j = 0; j < T - 1; j++) z->keys[j] = y->keys[j + T];
    if (!y->leaf)
        for (int j = 0; j < T; j++) z->c[j] = y->c[j + T];
    y->n = T - 1;

    for (int j = x->n; j >= i + 1; j--) x->c[j + 1] = x->c[j];
    x->c[i + 1] = z;
    for (int j = x->n - 1; j >= i; j--) x->keys[j + 1] = x->keys[j];
    x->keys[i] = y->keys[T - 1];
    x->n++;

    printf("  SPLIT child %d: median %d promoted\n", i, x->keys[i]);
}

static void insert_nonfull(Node *x, int k) {
    int i = x->n - 1;
    if (x->leaf) {
        while (i >= 0 && k < x->keys[i]) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = k;
        x->n++;
        printf("  Insert %d into leaf\n", k);
    } else {
        while (i >= 0 && k < x->keys[i]) i--;
        i++;
        if (x->c[i]->n == MAX_KEYS) {
            split_child(x, i);
            if (k > x->keys[i]) i++;
        }
        insert_nonfull(x->c[i], k);
    }
}

Node *btree_insert(Node *root, int k) {
    if (root == NULL) {
        root = new_node(1);
        root->keys[0] = k;
        root->n = 1;
        printf("Insert %d (root created)\n", k);
        return root;
    }
    printf("Insert %d:\n", k);
    if (root->n == MAX_KEYS) {
        Node *s = new_node(0);
        s->c[0] = root;
        split_child(s, 0);
        insert_nonfull(s, k);
        return s;
    }
    insert_nonfull(root, k);
    return root;
}

/* Returns 1 if k is in subtree rooted at x. */
int btree_search(Node *x, int k) {
    if (x == NULL) return 0;
    int i = 0;
    while (i < x->n && k > x->keys[i]) i++;
    if (i < x->n && k == x->keys[i]) return 1;
    if (x->leaf) return 0;
    return btree_search(x->c[i], k);
}

static void show(Node *x, int depth) {
    if (x == NULL) return;
    for (int i = 0; i < depth; i++) printf("  ");
    printf("[");
    for (int j = 0; j < x->n; j++) printf("%d%s", x->keys[j], j + 1 < x->n ? " " : "");
    printf("]\n");
    if (!x->leaf)
        for (int j = 0; j <= x->n; j++) show(x->c[j], depth + 1);
}

int main(void) {
    Node *root = NULL;
    int keys[] = {10, 20, 5, 6, 12, 30, 7, 17};
    int n = sizeof(keys) / sizeof(keys[0]);

    printf("=== B-tree (t=2): insert 10,20,5,6,12,30,7,17 ===\n");
    for (int i = 0; i < n; i++) {
        root = btree_insert(root, keys[i]);
        show(root, 0);
        printf("\n");
    }

    printf("Search 17: %s\n", btree_search(root, 17) ? "found" : "NOT found");
    printf("Search 25: %s\n", btree_search(root, 25) ? "found" : "NOT found");
    return 0;
}
