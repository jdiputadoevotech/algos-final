/*
 * dijkstra_blank.c — fill in Dijkstra (array-based, O(V^2)).
 *   Build: gcc -Wall -Wextra -std=c11 -o dijkstra_blank dijkstra_blank.c
 */
#include <stdio.h>
#include <limits.h>

#define V 5
#define INF (INT_MAX / 2)
static int W[V][V];

/* TODO: Dijkstra from source s.
 *   1. dist[i] = INF, dist[s] = 0, settled[i] = 0.
 *   2. Repeat V times:
 *        Find u: unsettled vertex with smallest dist.
 *        settled[u] = 1.
 *        For each v with edge u->v of weight w:
 *          if !settled[v] and dist[u] + w < dist[v]: dist[v] = dist[u] + w.
 *   3. Print dist[].
 */
void dijkstra(int s) { (void)s; (void)W; }

int main(void) {
    W[0][1] = 4; W[0][2] = 1;
    W[1][3] = 1;
    W[2][1] = 2; W[2][3] = 5;
    W[3][4] = 3;

    printf("Expected distances from 0: 0 3 1 4 7\n");
    dijkstra(0);
    return 0;
}
