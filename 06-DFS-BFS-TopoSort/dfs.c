/*
 * dfs.c — Depth-First Search with discover/finish timestamps.
 *         Matches the trace in 03-traces.md.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o dfs dfs.c
 */
#include <stdio.h>

#define V 6
static int adj[V][V];
static int deg[V];
static int color[V];   /* 0 white, 1 gray, 2 black */
static int disc[V], fin[V];
static int t_clock;

static void add_edge(int u, int v) { adj[u][deg[u]++] = v; }

void dfs_visit(int u) {
    color[u] = 1;
    disc[u] = ++t_clock;
    printf("  discover %d at t=%d\n", u, disc[u]);
    for (int i = 0; i < deg[u]; i++) {
        int w = adj[u][i];
        if (color[w] == 0) {
            printf("    tree edge %d -> %d\n", u, w);
            dfs_visit(w);
        } else if (color[w] == 1) {
            printf("    BACK edge %d -> %d  (cycle!)\n", u, w);
        } else {
            /* color[w] == 2: forward or cross edge */
            printf("    fwd/cross edge %d -> %d\n", u, w);
        }
    }
    color[u] = 2;
    fin[u] = ++t_clock;
    printf("  finish %d at t=%d\n", u, fin[u]);
}

void dfs_all(void) {
    for (int u = 0; u < V; u++) {
        if (color[u] == 0) {
            printf("DFS-visit from %d:\n", u);
            dfs_visit(u);
        }
    }
}

int main(void) {
    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3); add_edge(2, 4);
    add_edge(3, 5);
    add_edge(4, 5);

    dfs_all();
    printf("\nTimestamps:\n");
    for (int u = 0; u < V; u++)
        printf("  %d: discover=%d, finish=%d\n", u, disc[u], fin[u]);
    return 0;
}
