/*
 * dijkstra.c — Dijkstra's algorithm with a simple array PQ.
 *              Demo matches Trace 1 in 03-traces.md.
 *              O(V^2) — easy to read; swap in a heap for O((V+E) log V).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o dijkstra dijkstra.c
 */
#include <stdio.h>
#include <limits.h>

#define V 5
#define INF (INT_MAX / 2)

/* Adjacency matrix (0 = no edge). For sparse graphs use adjacency lists. */
static int W[V][V];

void dijkstra(int s) {
    int dist[V];
    int settled[V] = {0};
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
    }
    dist[s] = 0;

    printf("Dijkstra from %d:\n", s);

    for (int it = 0; it < V; it++) {
        /* Extract-min: scan all unsettled vertices for the smallest dist. */
        int u = -1;
        int best = INF;
        for (int i = 0; i < V; i++) {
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
        printf("  Iter %d: settle %d (dist=%d)\n", it + 1, u, dist[u]);

        /* Relax every outgoing edge of u. */
        for (int v = 0; v < V; v++) {
            int w = W[u][v];
            if (w == 0 || settled[v]) {
                continue;
            }
            int alt = dist[u] + w;
            if (alt < dist[v]) {
                printf("    relax %d->%d (w=%d): dist[%d] %d -> %d\n",
                       u, v, w, v, dist[v], alt);
                dist[v] = alt;
            } else {
                printf("    no relax %d->%d (w=%d): dist[%d] stays %d (alt=%d)\n",
                       u, v, w, v, dist[v], alt);
            }
        }
    }

    printf("\nFinal distances from %d:\n", s);
    for (int i = 0; i < V; i++) {
        printf("  dist[%d] = %d\n", i, dist[i]);
    }
}

int main(void) {
    /* Graph from 03-traces.md: 5 vertices, weighted edges (u, v, w). */
    W[0][1] = 4;
    W[0][2] = 1;
    W[1][3] = 1;
    W[2][1] = 2;
    W[2][3] = 5;
    W[3][4] = 3;

    dijkstra(0);
    return 0;
}
