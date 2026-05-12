/*
 * bellman_ford_blank.c — fill in Bellman-Ford with negative-cycle detection.
 *   Build: gcc -Wall -Wextra -std=c11 -o bellman_ford_blank bellman_ford_blank.c
 */
#include <stdio.h>
#include <limits.h>

#define INF (INT_MAX / 2)
typedef struct { int u, v, w; } Edge;

/* TODO:
 *  1. Set dist[i] = INF, dist[s] = 0.
 *  2. Repeat V-1 times: for every edge (u,v,w): if dist[u]+w < dist[v], relax.
 *  3. One more sweep: if any edge can still be relaxed → return 1 (neg cycle).
 *  4. Else return 0; dist[] holds the answers.
 */
int bellman_ford(int n, int m, const Edge edges[], int s, int dist[]) {
    (void)n; (void)m; (void)edges; (void)s; (void)dist;
    return 0;
}

int main(void) {
    Edge edges[] = {{0,1,4},{0,2,1},{1,3,1},{2,1,2},{2,3,5},{3,4,3}};
    int dist[5];
    int neg = bellman_ford(5, 6, edges, 0, dist);
    printf("neg_cycle = %d (expected 0)\n", neg);
    printf("distances:");
    for (int i = 0; i < 5; i++) printf(" %d", dist[i]);
    printf("   (expected 0 3 1 4 7)\n");
    return 0;
}
