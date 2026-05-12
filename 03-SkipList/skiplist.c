/*
 * skiplist.c — Skip List: insert, search, delete.
 * Demo seeds the RNG deterministically so output is reproducible.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o skiplist skiplist.c
 * Run:   ./skiplist
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEVEL 4   /* levels 0..MAX_LEVEL-1 (i.e. 4 levels total) */
#define P_NUM 1       /* promotion probability = P_NUM / P_DEN */
#define P_DEN 2

typedef struct Node {
    int key;
    int height;             /* number of forward pointers (levels 0..height-1) */
    struct Node *forward[]; /* flexible array */
} Node;

typedef struct {
    Node *header;
    int level;              /* highest non-empty level currently in use */
} SkipList;

static Node *make_node(int key, int height) {
    Node *n = malloc(sizeof(Node) + height * sizeof(Node *));
    n->key = key;
    n->height = height;
    for (int i = 0; i < height; i++) {
        n->forward[i] = NULL;
    }
    return n;
}

SkipList *sl_new(void) {
    SkipList *sl = malloc(sizeof(SkipList));
    sl->header = make_node(-1, MAX_LEVEL);
    sl->level = 0;
    return sl;
}

/* Pick a random tower height in 1..MAX_LEVEL using p = P_NUM/P_DEN. */
static int random_level(void) {
    int lvl = 1;
    while (lvl < MAX_LEVEL && (rand() % P_DEN) < P_NUM) {
        lvl++;
    }
    return lvl;
}

Node *sl_search(SkipList *sl, int key) {
    Node *cur = sl->header;
    printf("Search(%d):\n", key);

    /* Walk from the top level down to level 0. */
    for (int i = sl->level - 1; i >= 0; i--) {
        while (cur->forward[i] != NULL && cur->forward[i]->key < key) {
            printf("  L%d: at %d, forward=%d, advance.\n",
                   i, cur->key, cur->forward[i]->key);
            cur = cur->forward[i];
        }
        printf("  L%d: at %d, forward=%s, drop.\n",
               i, cur->key, (cur->forward[i] != NULL) ? "" : "NIL");
    }

    /* The candidate (if any) is right after `cur` on level 0. */
    cur = cur->forward[0];
    if (cur != NULL && cur->key == key) {
        printf("  FOUND %d\n", key);
        return cur;
    }
    printf("  NOT FOUND\n");
    return NULL;
}

void sl_insert(SkipList *sl, int key) {
    Node *update[MAX_LEVEL];
    Node *cur = sl->header;

    /* Same walk as search, recording the last node at each level. */
    for (int i = sl->level - 1; i >= 0; i--) {
        while (cur->forward[i] != NULL && cur->forward[i]->key < key) {
            cur = cur->forward[i];
        }
        update[i] = cur;
    }

    int new_level = random_level();
    if (new_level > sl->level) {
        /* New tower exceeds current max — header is the update at the new levels. */
        for (int i = sl->level; i < new_level; i++) {
            update[i] = sl->header;
        }
        sl->level = new_level;
    }

    cur = cur->forward[0];
    if (cur != NULL && cur->key == key) {
        printf("Insert(%d): already present, ignore.\n", key);
        return;
    }

    /* Splice the new node into levels 0..new_level-1. */
    Node *n = make_node(key, new_level);
    for (int i = 0; i < new_level; i++) {
        n->forward[i] = update[i]->forward[i];
        update[i]->forward[i] = n;
    }
    printf("Insert(%d): new node at height %d.\n", key, new_level);
}

void sl_delete(SkipList *sl, int key) {
    Node *update[MAX_LEVEL];
    Node *cur = sl->header;

    for (int i = sl->level - 1; i >= 0; i--) {
        while (cur->forward[i] != NULL && cur->forward[i]->key < key) {
            cur = cur->forward[i];
        }
        update[i] = cur;
    }

    cur = cur->forward[0];
    if (cur == NULL || cur->key != key) {
        printf("Delete(%d): not present.\n", key);
        return;
    }

    /* Splice the node out of every level it appears in. */
    for (int i = 0; i < sl->level; i++) {
        if (update[i]->forward[i] != cur) {
            break;
        }
        update[i]->forward[i] = cur->forward[i];
    }
    free(cur);

    /* Trim empty top levels. */
    while (sl->level > 0 && sl->header->forward[sl->level - 1] == NULL) {
        sl->level--;
    }
    printf("Delete(%d): removed.\n", key);
}

void sl_print(SkipList *sl) {
    for (int i = sl->level - 1; i >= 0; i--) {
        printf("L%d: H", i);
        for (Node *p = sl->header->forward[i]; p != NULL; p = p->forward[i]) {
            printf(" -> %d", p->key);
        }
        printf(" -> NIL\n");
    }
}

void sl_free(SkipList *sl) {
    Node *p = sl->header->forward[0];
    while (p != NULL) {
        Node *next = p->forward[0];
        free(p);
        p = next;
    }
    free(sl->header);
    free(sl);
}

int main(void) {
    srand(42); /* deterministic for reproducible output */
    SkipList *sl = sl_new();

    int keys[] = {5, 10, 20, 30, 40, 45, 50, 60, 70, 90};
    int n = sizeof(keys) / sizeof(keys[0]);

    printf("=== Inserting keys in order ===\n");
    for (int i = 0; i < n; i++) {
        sl_insert(sl, keys[i]);
    }

    printf("\n=== Final skip list ===\n");
    sl_print(sl);

    printf("\n=== Searches ===\n");
    sl_search(sl, 45);
    sl_search(sl, 35);

    printf("\n=== Delete 50 ===\n");
    sl_delete(sl, 50);
    sl_print(sl);

    sl_free(sl);
    return 0;
}
