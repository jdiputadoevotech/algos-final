/*
 * johnsons.c — Johnson's algorithm: Bellman-Ford reweight + V Dijkstras.
 *              Uses an array-based Dijkstra inside (O(V^2) per source) for clarity.
 *
 * Demo: 3-vertex graph with a negative edge, no negative cycle.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o johnsons johnsons.c
 */
#include <stdio.h>
#include <limits.h>

#define INF (INT_MAX / 4)

typedef struct { int u, v, w; } Edge;

/* Returns 1 if a negative cycle is reachable from s. */
static int bellman_ford(int n, int m, const Edge *edges, int s, int *dist) {
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int it = 0; it < n - 1; it++) {
        for (int e = 0; e < m; e++) {
            int u = edges[e].u, v = edges[e].v, w = edges[e].w;
            if (dist[u] < INF && dist[u] + w < dist[v]) dist[v] = dist[u] + w;
        }
    }
    for (int e = 0; e < m; e++) {
        int u = edges[e].u, v = edges[e].v, w = edges[e].w;
        if (dist[u] < INF && dist[u] + w < dist[v]) return 1;
    }
    return 0;
}

/* Array-based Dijkstra with the reweighted matrix. */
static void dijkstra(int n, int W[][16], int s, int *dist) {
    int settled[16] = {0};
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1, best = INF;
        for (int i = 0; i < n; i++) if (!settled[i] && dist[i] < best) { best = dist[i]; u = i; }
        if (u == -1) break;
        settled[u] = 1;
        for (int v = 0; v < n; v++) {
            if (W[u][v] < INF && dist[u] + W[u][v] < dist[v]) dist[v] = dist[u] + W[u][v];
        }
    }
}

int main(void) {
    /* Graph: 3 vertices, edges: 0->1 (3), 0->2 (5), 1->2 (-4). */
    int n = 3;
    Edge orig[] = { {0,1,3}, {0,2,5}, {1,2,-4} };
    int m = sizeof(orig) / sizeof(orig[0]);

    /* === Phase 1: add dummy vertex q (index n), zero edges to each. === */
    int n1 = n + 1;
    Edge augmented[16];
    int m1 = 0;
    for (int i = 0; i < m; i++) augmented[m1++] = orig[i];
    for (int v = 0; v < n; v++) augmented[m1++] = (Edge){n, v, 0};

    /* === Phase 2: Bellman-Ford from q to get h[]. === */
    int h_full[16];
    if (bellman_ford(n1, m1, augmented, n, h_full)) {
        printf("Negative cycle detected — aborting Johnson's.\n");
        return 0;
    }
    printf("h[] from dummy vertex: ");
    for (int i = 0; i < n; i++) printf("%d ", h_full[i]);
    printf("\n");

    /* === Phase 3: reweight edges into a matrix. === */
    int W[16][16];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) W[i][j] = INF;
    for (int i = 0; i < m; i++) {
        int u = orig[i].u, v = orig[i].v, w = orig[i].w;
        W[u][v] = w + h_full[u] - h_full[v];
        printf("reweight (%d,%d): %d + h[%d](%d) - h[%d](%d) = %d\n",
               u, v, w, u, h_full[u], v, h_full[v], W[u][v]);
    }

    /* === Phase 4: Dijkstra from each vertex on W; recover originals. === */
    printf("\nAll-pairs distances (original):\n");
    int D[16];
    for (int s = 0; s < n; s++) {
        dijkstra(n, W, s, D);
        printf("  from %d:", s);
        for (int t = 0; t < n; t++) {
            if (D[t] >= INF) printf(" INF");
            else printf(" %d", D[t] - h_full[s] + h_full[t]);
        }
        printf("\n");
    }
    return 0;
}
