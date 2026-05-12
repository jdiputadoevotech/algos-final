/*
 * bfs_blank.c — fill in BFS.
 *   Build: gcc -Wall -Wextra -std=c11 -o bfs_blank bfs_blank.c
 */
#include <stdio.h>

#define V 6
static int adj[V][V];
static int deg[V];
static void add_edge(int u, int v) { adj[u][deg[u]++] = v; }

/* TODO: BFS from s.
 *  1. dist[s]=0, visited[s]=1, enqueue s.
 *  2. While queue not empty:
 *       u = dequeue; for each neighbor v of u:
 *         if !visited[v]: mark, dist[v]=dist[u]+1, enqueue.
 *  3. Print dist[] for every vertex.
 */
void bfs(int s) { (void)s; (void)adj; (void)deg; }

int main(void) {
    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3); add_edge(2, 4);
    add_edge(3, 5); add_edge(4, 5);

    printf("Expected distances from 0: 0,1,1,2,2,3\n");
    bfs(0);
    return 0;
}
