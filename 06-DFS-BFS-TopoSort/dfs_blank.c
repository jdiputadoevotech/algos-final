/*
 * dfs_blank.c — fill in DFS with timestamps.
 *   Build: gcc -Wall -Wextra -std=c11 -o dfs_blank dfs_blank.c
 */
#include <stdio.h>

#define V 6
static int adj[V][V];
static int deg[V];
static int color[V], disc[V], fin[V];
static int t_clock;

static void add_edge(int u, int v) { adj[u][deg[u]++] = v; }

/* TODO: recursive DFS from u.
 *  - Mark gray, set disc[u] = ++t_clock.
 *  - For each neighbor w:
 *      white  → tree edge, recurse.
 *      gray   → back edge (cycle).
 *      black  → forward or cross edge.
 *  - Mark black, set fin[u] = ++t_clock.
 */
void dfs_visit(int u) { (void)u; (void)color; (void)disc; (void)fin; (void)t_clock; (void)adj; (void)deg; }

void dfs_all(void) {
    for (int u = 0; u < V; u++) if (color[u] == 0) dfs_visit(u);
}

int main(void) {
    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3); add_edge(2, 4);
    add_edge(3, 5); add_edge(4, 5);

    dfs_all();
    printf("Expected discover times (graph from notes): 0=1,1=2,2=8,3=3,4=9,5=4\n");
    printf("Expected finish   times: 0=12,1=7,2=11,3=6,4=10,5=5\n");
    for (int u = 0; u < V; u++) printf("  %d: d=%d f=%d\n", u, disc[u], fin[u]);
    return 0;
}
