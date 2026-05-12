# 06 — DFS, BFS, Topo Sort: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** What data structure does BFS use to track the order of vertices to visit?

A. Stack (LIFO)
B. Queue (FIFO)
C. Priority queue (min-heap)
D. Hash set

---

**Q2.** What is the time complexity of BFS (or DFS) on a graph with adjacency-list representation?

A. O(V)
B. O(E)
C. O(V + E)
D. O(V · E)

---

**Q3.** For an **unweighted** graph, BFS computes the shortest path from the source to every other vertex.

A. True
B. False — BFS only finds *some* path.
C. False — only Dijkstra does.
D. False — only DFS does.

---

**Q4.** A graph contains a **back edge** during DFS. What does this imply?

A. The graph is bipartite.
B. The graph contains a cycle.
C. There is no path from the source.
D. The graph has more than one connected component.

---

**Q5.** Topological sorting is defined on which class of graphs?

A. Any undirected graph
B. Any directed graph
C. Directed acyclic graphs (DAGs) only
D. Bipartite graphs only

---

**Q6.** *On this iteration*: Kahn's algorithm has popped vertex 2 from its queue. The output so far is `[0, 1, 2]`. The neighbors of 2 are `{3, 4}` with current in-degrees 1 and 1. What happens next?

A. Both 3 and 4 are added to the output immediately.
B. In-degrees of 3 and 4 are decremented to 0, both enqueued.
C. 2 is re-enqueued.
D. The algorithm halts because a cycle is detected.

---

**Q7.** What is the relationship between **DFS finish times** and a topological order?

A. The vertex with the **earliest** finish time comes first.
B. The vertex with the **latest** finish time comes first (reverse-finish order).
C. Finish times are unrelated to topological order.
D. They match the order of discovery times instead.

---

**Q8.** During DFS on an undirected graph, an edge from `u` to an already-visited vertex `v` indicates a cycle if and only if:

A. v is the immediate parent of u in the DFS tree.
B. v is NOT the immediate parent of u in the DFS tree.
C. u has no other neighbors.
D. v is the DFS source.

---

**Q9.** A directed graph G has 5 vertices and you ran Kahn's algorithm. The output has 4 vertices. What can you conclude?

A. G has no cycles.
B. G has at least one cycle (so it's not a DAG).
C. G is disconnected but acyclic.
D. The algorithm made an error.

---

**Q10.** Which of these problems can DFS solve that BFS **cannot** (without significant modification)?

A. Counting nodes
B. Finding any path between two vertices
C. Detecting bipartiteness in an undirected graph
D. Topological sort via post-order

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | B | BFS is FIFO; that's what gives it the level-by-level property.                          |
| 2  | C | Visit every vertex + every edge once.                                                   |
| 3  | A | Each vertex's first time being reached is via a shortest path (in edges).                |
| 4  | B | Back edge = edge to ancestor = cycle.                                                   |
| 5  | C | Cycles preclude topological ordering.                                                   |
| 6  | B | Decrement, and any neighbor whose in-degree becomes 0 is enqueued.                      |
| 7  | B | Reverse-finish order = topological order.                                               |
| 8  | B | Edge back to a non-parent ancestor → cycle.                                             |
| 9  | B | Kahn's output size < V iff some vertex was never freed → cycle.                          |
| 10 | D | DFS post-order naturally gives topo sort; Kahn's (BFS-like) also does it, but the "post-order" technique is DFS-specific. |
