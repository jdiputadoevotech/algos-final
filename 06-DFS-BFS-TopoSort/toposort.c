/*
 * toposort.c — Topological sort via Kahn's algorithm (BFS over in-degrees).
 *              Detects cycles (output size < V).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o toposort toposort.c
 */
#include <stdio.h>

#define V 6
static int adj[V][V];
static int deg[V];          /* out-degree (number of neighbors stored) */
static int indeg[V];

static void add_edge(int u, int v) {
    adj[u][deg[u]++] = v;
    indeg[v]++;
}

void kahn(void) {
    int queue[V], head = 0, tail = 0;
    int out[V], k = 0;

    for (int u = 0; u < V; u++)
        if (indeg[u] == 0) queue[tail++] = u;

    printf("Kahn's algorithm trace:\n");
    while (head < tail) {
        int u = queue[head++];
        out[k++] = u;
        printf("  pop %d -> output\n", u);
        for (int i = 0; i < deg[u]; i++) {
            int w = adj[u][i];
            indeg[w]--;
            printf("    decrement indeg[%d] -> %d\n", w, indeg[w]);
            if (indeg[w] == 0) {
                queue[tail++] = w;
                printf("    enqueue %d\n", w);
            }
        }
    }

    if (k < V) {
        printf("\nCYCLE DETECTED (output size %d < V=%d)\n", k, V);
    } else {
        printf("\nTopological order:");
        for (int i = 0; i < k; i++) printf(" %d", out[i]);
        printf("\n");
    }
}

int main(void) {
    /* Same DAG as 03-traces.md */
    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3); add_edge(2, 4);
    add_edge(3, 5);
    add_edge(4, 5);

    kahn();
    return 0;
}
