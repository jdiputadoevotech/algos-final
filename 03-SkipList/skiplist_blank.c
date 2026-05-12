/*
 * skiplist_blank.c — fill in skip-list search and insert.
 *   Build: gcc -Wall -Wextra -std=c11 -o skiplist_blank skiplist_blank.c
 *
 * Hints:
 *   - Search: start at sl->header, level = sl->level - 1, walk forward while
 *     forward[i] && forward[i]->key < key, else drop level. Stop at level 0.
 *   - Insert: same walk, but record update[i] = last node at level i.
 *     Pick new_level via random_level(). If new_level > sl->level, extend
 *     update[] with header for the new levels. Splice new node into levels 0..new_level-1.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_LEVEL 4
#define P_NUM 1
#define P_DEN 2

typedef struct Node {
    int key;
    int height;
    struct Node *forward[];
} Node;

typedef struct {
    Node *header;
    int level;
} SkipList;

static Node *make_node(int key, int height) {
    Node *n = malloc(sizeof(Node) + height * sizeof(Node *));
    n->key = key;
    n->height = height;
    for (int i = 0; i < height; i++) n->forward[i] = NULL;
    return n;
}

SkipList *sl_new(void) {
    SkipList *sl = malloc(sizeof(SkipList));
    sl->header = make_node(-1, MAX_LEVEL);
    sl->level = 0;
    return sl;
}

static int random_level(void) {
    int lvl = 1;
    while (lvl < MAX_LEVEL && (rand() % P_DEN) < P_NUM) lvl++;
    return lvl;
}

/* TODO: search for key. Return matching node, or NULL. */
Node *sl_search(SkipList *sl, int key) {
    (void)sl; (void)key;
    return NULL;
}

/* TODO: insert key. Use random_level() for the new node's tower. */
void sl_insert(SkipList *sl, int key) {
    (void)sl; (void)key;
    (void)make_node; (void)random_level;
}

void sl_print(SkipList *sl) {
    for (int i = sl->level - 1; i >= 0; i--) {
        printf("L%d: H", i);
        for (Node *p = sl->header->forward[i]; p; p = p->forward[i]) {
            printf(" -> %d", p->key);
        }
        printf(" -> NIL\n");
    }
}

int main(void) {
    srand(42);
    SkipList *sl = sl_new();
    int keys[] = {5, 10, 20, 30, 40, 50};
    for (int i = 0; i < 6; i++) sl_insert(sl, keys[i]);
    sl_print(sl);
    printf("Search 30: %s\n", sl_search(sl, 30) ? "found" : "NOT found");
    printf("Search 35: %s\n", sl_search(sl, 35) ? "found" : "NOT found");
    return 0;
}
