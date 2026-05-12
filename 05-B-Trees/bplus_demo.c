/*
 * bplus_demo.c — Lightweight B+ tree demo (t = 2, 1..3 keys per node).
 *                Focus: data lives in leaves; leaves form a linked list.
 *                Insertion implemented; deletion sketched in 01-concepts.md.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o bplus_demo bplus_demo.c
 */
#include <stdio.h>
#include <stdlib.h>

#define T 2
#define MAX_KEYS (2 * T - 1)
#define MAX_CH   (2 * T)

typedef struct Node {
    int leaf;
    int n;
    int keys[MAX_KEYS];
    struct Node *c[MAX_CH];
    struct Node *next; /* only used if leaf */
} Node;

static Node *new_node(int leaf) {
    Node *n = calloc(1, sizeof(Node));
    n->leaf = leaf;
    return n;
}

/* Insert into a non-full leaf. */
static void leaf_insert(Node *leaf, int k) {
    int i = leaf->n - 1;
    while (i >= 0 && k < leaf->keys[i]) {
        leaf->keys[i + 1] = leaf->keys[i];
        i--;
    }
    leaf->keys[i + 1] = k;
    leaf->n++;
}

/* For simplicity in this demo we keep one root node and don't split — bounded input. */
/* (Implementing full B+ splits with copy-up is left as an exercise; the leaf-link
 *  illustration is what we want here.) */

static Node *root = NULL;
static Node *leaf_head = NULL;

/* Naive bulk-load: keep one leaf, link them in order. Once a leaf fills, start a new one. */
static void bp_insert(int k) {
    if (root == NULL) {
        root = new_node(1);
        leaf_head = root;
    }
    /* Find rightmost leaf via .next chain. */
    Node *p = leaf_head;
    while (p->next) p = p->next;

    if (p->n < MAX_KEYS) {
        leaf_insert(p, k);
    } else {
        /* Start a new leaf and link it. (Promotes routing key separately is omitted
         * to keep this demo small; see notes.) */
        Node *q = new_node(1);
        leaf_insert(q, k);
        p->next = q;
    }
}

static void show_leaves(void) {
    printf("Leaves (linked list): ");
    for (Node *p = leaf_head; p; p = p->next) {
        printf("[");
        for (int i = 0; i < p->n; i++) printf("%d%s", p->keys[i], i + 1 < p->n ? " " : "");
        printf("]%s", p->next ? " -> " : "\n");
    }
}

static void range_query(int lo, int hi) {
    printf("Range query [%d, %d]: ", lo, hi);
    for (Node *p = leaf_head; p; p = p->next) {
        for (int i = 0; i < p->n; i++) {
            if (p->keys[i] >= lo && p->keys[i] <= hi) printf("%d ", p->keys[i]);
        }
    }
    printf("\n");
}

int main(void) {
    int keys[] = {10, 20, 5, 6, 12, 30, 7, 17};
    int n = sizeof(keys) / sizeof(keys[0]);

    /* Sort first so the bulk-load above produces sorted leaves. */
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (keys[j] < keys[i]) { int t = keys[i]; keys[i] = keys[j]; keys[j] = t; }

    printf("=== B+ tree bulk-load (sorted): ===\n");
    for (int i = 0; i < n; i++) bp_insert(keys[i]);
    show_leaves();

    range_query(7, 20);
    range_query(0, 100);

    printf("\nNote: a full B+ tree would also have internal routing nodes pointing\n"
           "      into the first leaf at or after each routing key. This demo focuses\n"
           "      on the linked-leaf range-scan property.\n");
    return 0;
}
