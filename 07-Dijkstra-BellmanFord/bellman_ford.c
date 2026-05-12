/*
 * bellman_ford.c — Bellman-Ford SSSP with negative-cycle detection.
 *                  Demo on the trace graph; also a graph with a negative cycle.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o bellman_ford bellman_ford.c
 */
#include <stdio.h>
#include <limits.h>

#define INF (INT_MAX / 2)

typedef struct { int u, v, w; } Edge;

/* Returns 1 if a negative cycle is reachable from s. */
int bellman_ford(int n, int m, const Edge edges[], int s, int dist[]) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[s] = 0;

    /* Relax every edge, up to n-1 times. */
    for (int it = 1; it <= n - 1; it++) {
        int changed = 0;
        printf("Iteration %d:\n", it);

        for (int e = 0; e < m; e++) {
            int u = edges[e].u;
            int v = edges[e].v;
            int w = edges[e].w;

            if (dist[u] == INF) {
                continue;
            }
            int alt = dist[u] + w;
            if (alt < dist[v]) {
                printf("  relax (%d,%d,%d): dist[%d] %d -> %d\n",
                       u, v, w, v, dist[v], alt);
                dist[v] = alt;
                changed = 1;
            }
        }

        if (!changed) {
            printf("  no changes — early exit.\n");
            break;
        }
    }

    /* Detection pass: if any edge can still be relaxed, there's a negative cycle. */
    for (int e = 0; e < m; e++) {
        int u = edges[e].u;
        int v = edges[e].v;
        int w = edges[e].w;

        if (dist[u] == INF) {
            continue;
        }
        if (dist[u] + w < dist[v]) {
            printf("Negative cycle detected via edge (%d,%d,%d)\n", u, v, w);
            return 1;
        }
    }
    return 0;
}

int main(void) {
    /* Demo 1: same graph as Trace 2, no negative weights. */
    Edge edges1[] = {
        {0, 1,  4},
        {0, 2,  1},
        {1, 3,  1},
        {2, 1,  2},
        {2, 3,  5},
        {3, 4,  3},
    };
    int n = 5;
    int m = sizeof(edges1) / sizeof(edges1[0]);
    int dist[5];

    printf("=== Bellman-Ford (no negative cycle) ===\n");
    bellman_ford(n, m, edges1, 0, dist);

    printf("Distances from 0:");
    for (int i = 0; i < n; i++) {
        printf(" %d", dist[i]);
    }
    printf("   (expected 0 3 1 4 7)\n\n");

    /* Demo 2: add a negative cycle 4 → 1 with weight -10. */
    Edge edges2[] = {
        {0, 1,   4},
        {0, 2,   1},
        {1, 3,   1},
        {2, 1,   2},
        {2, 3,   5},
        {3, 4,   3},
        {4, 1, -10},
    };
    int m2 = sizeof(edges2) / sizeof(edges2[0]);
    int dist2[5];

    printf("=== Bellman-Ford (with negative cycle) ===\n");
    int neg = bellman_ford(n, m2, edges2, 0, dist2);
    if (!neg) {
        printf("Distances:");
        for (int i = 0; i < n; i++) {
            printf(" %d", dist2[i]);
        }
        printf("\n");
    }
    return 0;
}
