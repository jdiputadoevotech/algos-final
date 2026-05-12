/*
 * floyd_warshall_blank.c — fill in the three nested loops.
 *   Build: gcc -Wall -Wextra -std=c11 -o floyd_warshall_blank floyd_warshall_blank.c
 */
#include <stdio.h>
#include <limits.h>

#define V 4
#define INF (INT_MAX / 4)

/* TODO: in-place all-pairs shortest paths.
 * Recurrence:  D[i][j] = min( D[i][j], D[i][k] + D[k][j] )
 * Order: k outermost, then i, then j.
 * After the triple loop, check D[i][i] < 0 to detect a negative cycle.
 */
void floyd_warshall(int D[V][V]) { (void)D; }

int main(void) {
    int D[V][V] = {
        {0,   3,   8,  -4},
        {INF, 0,   1,   7},
        {4,   INF, 0,   INF},
        {2,   INF, -5,  0}
    };
    floyd_warshall(D);

    printf("Final matrix:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (D[i][j] >= INF) printf("   INF");
            else printf("%6d", D[i][j]);
        }
        printf("\n");
    }
    printf("(graph contains a negative cycle 0->3->2->0 of weight -5)\n");
    return 0;
}
