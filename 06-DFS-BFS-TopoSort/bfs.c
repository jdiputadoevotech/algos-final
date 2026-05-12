/*
 * bfs.c — Breadth-First Search on the directed graph from 03-traces.md.
 * Prints visit order and shortest distances (in edges) from source 0.
 *
 * Build: gcc -Wall -Wextra -std=c11 -o bfs bfs.c
 */
#include <stdio.h>

#define V 6

/* Adjacency list as fixed arrays (small graph for the demo). */
static int adj[V][V];
static int deg[V];

static void add_edge(int u, int v) {
    adj[u][deg[u]] = v;
    deg[u]++;
}

void bfs(int s) {
    int visited[V] = {0};
    int dist[V];
    for (int i = 0; i < V; i++) {
        dist[i] = -1;
    }

    int queue[V];
    int head = 0;
    int tail = 0;

    queue[tail] = s;
    tail++;
    visited[s] = 1;
    dist[s] = 0;

    printf("BFS from %d:\n", s);

    while (head < tail) {
        int u = queue[head];
        head++;
        printf("  Visit %d (dist=%d)\n", u, dist[u]);

        for (int i = 0; i < deg[u]; i++) {
            int w = adj[u][i];

            if (!visited[w]) {
                visited[w] = 1;
                dist[w] = dist[u] + 1;
                queue[tail] = w;
                tail++;
                printf("    discover %d via %d, dist=%d\n", w, u, dist[w]);
            } else {
                printf("    skip %d (already visited)\n", w);
            }
        }
    }

    printf("\nDistances from %d:", s);
    for (int i = 0; i < V; i++) {
        printf(" %d→%d", i, dist[i]);
    }
    printf("\n");
}

int main(void) {
    /* Graph from 03-traces.md */
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3);
    add_edge(2, 4);
    add_edge(3, 5);
    add_edge(4, 5);

    bfs(0);
    return 0;
}
