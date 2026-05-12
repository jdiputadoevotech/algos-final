/*
 * floyd_warshall.c — All-pairs shortest paths via DP in O(V^3).
 *                    Demo uses the graph from 03-traces.md (with negative cycle).
 *
 * Build: gcc -Wall -Wextra -std=c11 -o floyd_warshall floyd_warshall.c
 */
#include <stdio.h>
#include <limits.h>

#define V 4
#define INF (INT_MAX / 4)

static void print_matrix(int D[V][V], const char *label) {
    printf("%s:\n      ", label);
    for (int j = 0; j < V; j++) {
        printf("%6d", j);
    }
    printf("\n");

    for (int i = 0; i < V; i++) {
        printf("  %d: ", i);
        for (int j = 0; j < V; j++) {
            if (D[i][j] >= INF) {
                printf("   INF");
            } else {
                printf("%6d", D[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void floyd_warshall(int D[V][V]) {
    print_matrix(D, "Initial (D^0)");

    /* Try every vertex k as an intermediate. */
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                int via_k = D[i][k] + D[k][j];
                if (via_k < D[i][j]) {
                    D[i][j] = via_k;
                }
            }
        }

        char buf[40];
        snprintf(buf, sizeof(buf), "After k = %d", k);
        print_matrix(D, buf);
    }

    /* Negative-cycle detection: any D[i][i] < 0 means a cycle through i has negative weight. */
    for (int i = 0; i < V; i++) {
        if (D[i][i] < 0) {
            printf("NEGATIVE CYCLE DETECTED — vertex %d has D[i][i] = %d\n",
                   i, D[i][i]);
            return;
        }
    }
    printf("No negative cycle.\n");
}

int main(void) {
    int D[V][V] = {
        {0,   3,   8,  -4},
        {INF, 0,   1,   7},
        {4,   INF, 0,   INF},
        {2,   INF, -5,  0},
    };
    floyd_warshall(D);
    return 0;
}
