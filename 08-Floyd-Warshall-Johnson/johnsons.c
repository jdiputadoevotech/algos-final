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
#define MAXV 16

typedef struct {
    int u;
    int v;
    int w;
} Edge;

/* Bellman-Ford from source s. Returns 1 if a negative cycle is reachable. */
static int bellman_ford(int n, int m, const Edge *edges, int s, int *dist) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[s] = 0;

    /* Relax every edge up to n-1 times. */
    for (int it = 0; it < n - 1; it++) {
        for (int e = 0; e < m; e++) {
            int u = edges[e].u;
            int v = edges[e].v;
            int w = edges[e].w;

            if (dist[u] == INF) {
                continue;
            }
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    /* Detection pass. */
    for (int e = 0; e < m; e++) {
        int u = edges[e].u;
        int v = edges[e].v;
        int w = edges[e].w;

        if (dist[u] == INF) {
            continue;
        }
        if (dist[u] + w < dist[v]) {
            return 1;
        }
    }
    return 0;
}

/* Array-based Dijkstra on a square weight matrix W of size n. */
static void dijkstra(int n, int W[][MAXV], int s, int *dist) {
    int settled[MAXV] = {0};
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[s] = 0;

    for (int it = 0; it < n; it++) {
        /* Extract-min from unsettled vertices. */
        int u = -1;
        int best = INF;
        for (int i = 0; i < n; i++) {
            if (settled[i]) {
                continue;
            }
            if (dist[i] < best) {
                best = dist[i];
                u = i;
            }
        }
        if (u == -1) {
            break;
        }

        settled[u] = 1;

        /* Relax every outgoing edge of u. */
        for (int v = 0; v < n; v++) {
            if (W[u][v] >= INF) {
                continue;
            }
            if (dist[u] + W[u][v] < dist[v]) {
                dist[v] = dist[u] + W[u][v];
            }
        }
    }
}

int main(void) {
    /* Graph: 3 vertices, edges: 0->1 (3), 0->2 (5), 1->2 (-4). */
    int n = 3;
    Edge orig[] = {
        {0, 1,  3},
        {0, 2,  5},
        {1, 2, -4},
    };
    int m = sizeof(orig) / sizeof(orig[0]);

    /* === Phase 1: add dummy vertex q (index n) with zero-weight edges to each. === */
    int n_aug = n + 1;
    Edge augmented[MAXV];
    int m_aug = 0;
    for (int i = 0; i < m; i++) {
        augmented[m_aug] = orig[i];
        m_aug++;
    }
    for (int v = 0; v < n; v++) {
        augmented[m_aug].u = n;
        augmented[m_aug].v = v;
        augmented[m_aug].w = 0;
        m_aug++;
    }

    /* === Phase 2: Bellman-Ford from q to get h[]. === */
    int h_full[MAXV];
    if (bellman_ford(n_aug, m_aug, augmented, n, h_full)) {
        printf("Negative cycle detected — aborting Johnson's.\n");
        return 0;
    }

    printf("h[] from dummy vertex: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", h_full[i]);
    }
    printf("\n");

    /* === Phase 3: reweight edges into a matrix. === */
    int W[MAXV][MAXV];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            W[i][j] = INF;
        }
    }
    for (int i = 0; i < m; i++) {
        int u = orig[i].u;
        int v = orig[i].v;
        int w = orig[i].w;
        W[u][v] = w + h_full[u] - h_full[v];
        printf("reweight (%d,%d): %d + h[%d](%d) - h[%d](%d) = %d\n",
               u, v, w, u, h_full[u], v, h_full[v], W[u][v]);
    }

    /* === Phase 4: Dijkstra from each vertex on W; recover original distances. === */
    printf("\nAll-pairs distances (original):\n");
    int D[MAXV];

    for (int s = 0; s < n; s++) {
        dijkstra(n, W, s, D);

        printf("  from %d:", s);
        for (int t = 0; t < n; t++) {
            if (D[t] >= INF) {
                printf(" INF");
            } else {
                int original = D[t] - h_full[s] + h_full[t];
                printf(" %d", original);
            }
        }
        printf("\n");
    }
    return 0;
}
