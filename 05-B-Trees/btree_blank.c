/*
 * btree_blank.c — fill in split_child and insert_nonfull.
 *   Build: gcc -Wall -Wextra -std=c11 -o btree_blank btree_blank.c
 */
#include <stdio.h>
#include <stdlib.h>

#define T 2
#define MAX_KEYS (2 * T - 1)
#define MAX_CH   (2 * T)

typedef struct Node {
    int n;
    int leaf;
    int keys[MAX_KEYS];
    struct Node *c[MAX_CH];
} Node;

static Node *new_node(int leaf) {
    Node *x = calloc(1, sizeof(Node));
    x->leaf = leaf;
    return x;
}

/* TODO: split x->c[i], which is full (has 2t-1 keys).
 *  1. Create z = new node with same leaf-ness as y = x->c[i].
 *  2. Move y's top (T-1) keys (and top T children if !leaf) into z.
 *  3. Shift x's children & keys right of position i to make room.
 *  4. Insert y's median key (y->keys[T-1]) into x->keys[i].
 *  5. x->c[i+1] = z; x->n++; y->n = T-1;
 */
static void split_child(Node *x, int i) {
    (void)x; (void)i; (void)new_node;
}

/* TODO: insert key k into the non-full node x.
 *  - If leaf: shift larger keys right and place k.
 *  - Else: find child index i. If c[i] is full, split it; possibly advance i.
 *          Recurse into c[i].
 */
static void insert_nonfull(Node *x, int k) {
    (void)x; (void)k; (void)split_child;
}

Node *btree_insert(Node *root, int k) {
    if (root == NULL) {
        root = new_node(1);
        root->keys[0] = k;
        root->n = 1;
        return root;
    }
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

int btree_search(Node *x, int k) {
    if (x == NULL) return 0;
    int i = 0;
    while (i < x->n && k > x->keys[i]) i++;
    if (i < x->n && k == x->keys[i]) return 1;
    if (x->leaf) return 0;
    return btree_search(x->c[i], k);
}

int main(void) {
    Node *root = NULL;
    int keys[] = {10, 20, 5, 6, 12, 30, 7, 17};
    for (int i = 0; i < 8; i++) root = btree_insert(root, keys[i]);
    printf("Search 17 -> %s (expected found)\n", btree_search(root, 17) ? "found" : "NOT");
    printf("Search 25 -> %s (expected NOT found)\n", btree_search(root, 25) ? "found" : "NOT");
    return 0;
}
