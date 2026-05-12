/*
 * toposort_blank.c — fill in Kahn's algorithm.
 *   Build: gcc -Wall -Wextra -std=c11 -o toposort_blank toposort_blank.c
 */
#include <stdio.h>

#define V 6
static int adj[V][V];
static int deg[V], indeg[V];

static void add_edge(int u, int v) { adj[u][deg[u]++] = v; indeg[v]++; }

/* TODO: Kahn's algorithm.
 *  1. Enqueue every vertex with in-degree 0.
 *  2. While queue not empty:
 *       u = dequeue; append to output;
 *       for each neighbor w: indeg[w]--; if 0, enqueue w.
 *  3. If output size < V, report cycle.
 */
void kahn(void) { (void)adj; (void)deg; (void)indeg; }

int main(void) {
    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3); add_edge(2, 4);
    add_edge(3, 5); add_edge(4, 5);

    printf("Expected one valid topo order: 0 1 2 3 4 5\n");
    kahn();
    return 0;
}
