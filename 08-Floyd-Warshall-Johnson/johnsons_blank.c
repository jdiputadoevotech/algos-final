/*
 * johnsons_blank.c — fill in Johnson's algorithm.
 *   Build: gcc -Wall -Wextra -std=c11 -o johnsons_blank johnsons_blank.c
 *
 * Steps to implement:
 *   1. Add dummy vertex q with q->v weight 0 for every v.
 *   2. Run Bellman-Ford from q to get h[v]. If neg cycle → abort.
 *   3. Reweight: w'(u,v) = w(u,v) + h[u] - h[v].
 *   4. Run Dijkstra from every vertex on w'; recover d(u,v) = d'(u,v) - h[u] + h[v].
 */
#include <stdio.h>
#include <limits.h>

#define INF (INT_MAX / 4)
typedef struct { int u, v, w; } Edge;

/* TODO: Bellman-Ford; returns 1 if negative cycle, 0 otherwise. dist[] gets filled. */
int bellman_ford(int n, int m, const Edge *edges, int s, int *dist) {
    (void)n; (void)m; (void)edges; (void)s; (void)dist;
    return 0;
}

/* TODO: Dijkstra (array PQ) on weight matrix W[][]. */
void dijkstra(int n, int W[][16], int s, int *dist) {
    (void)n; (void)W; (void)s; (void)dist;
}

/* TODO: Johnson's all-pairs shortest path. Print D[u][v] for every pair. */
void johnsons(int n, int m, const Edge *edges) {
    (void)n; (void)m; (void)edges;
    (void)bellman_ford; (void)dijkstra;
}

int main(void) {
    Edge edges[] = { {0,1,3}, {0,2,5}, {1,2,-4} };
    printf("Expected pair distances (from each source 0..2):\n");
    printf("  from 0: 0 3 -1\n  from 1: INF 0 -4\n  from 2: INF INF 0\n");
    johnsons(3, 3, edges);
    return 0;
}
