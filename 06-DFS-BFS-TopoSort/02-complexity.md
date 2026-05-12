# 06 — DFS, BFS, Topological Sort: Complexity

`V` = vertices, `E` = edges.

| Algorithm        | Time     | Space (aux) | Notes                                                |
| ---------------- | -------- | ----------- | ---------------------------------------------------- |
| BFS              | O(V + E) | O(V)        | Queue + visited array.                               |
| DFS (recursive)  | O(V + E) | O(V)        | Recursion stack up to depth O(V).                    |
| DFS (iterative)  | O(V + E) | O(V)        | Explicit stack.                                      |
| Topo sort (Kahn) | O(V + E) | O(V)        | Queue + in-degree array.                             |
| Topo sort (DFS)  | O(V + E) | O(V)        | Output stack / list.                                 |

For **adjacency-matrix** representation: BFS/DFS become O(V²) because finding neighbors is O(V) per vertex.

| Representation     | BFS / DFS time   | Best for          |
| ------------------ | ---------------- | ----------------- |
| Adjacency list     | **O(V + E)**     | Sparse graphs     |
| Adjacency matrix   | O(V²)            | Dense graphs / O(1) edge queries |

## Why O(V + E)?

- Each vertex is enqueued/popped/visited **at most once** → O(V).
- For each vertex `u`, we examine each of its outgoing edges once → over all vertices, that's exactly E edge inspections (or 2E in undirected, still O(E)).
- Total: O(V + E).

## Space

- **Visited / color** array: O(V).
- **Queue (BFS)** or **stack (DFS)**: up to O(V) in the worst case (e.g., a star graph for BFS; a chain for DFS).
- **Output / parent / dist arrays**: O(V).

So overall O(V) auxiliary space, plus O(V + E) to store the graph itself.

## Comparison

| Property                  | BFS              | DFS               |
| ------------------------- | ---------------- | ----------------- |
| Data structure            | Queue            | Stack / recursion |
| Vertex order              | Level-by-level   | Depth-first       |
| Shortest path (unweighted)| **Yes**          | No                |
| Topological sort          | Indirectly (Kahn) | Yes (post-order) |
| SCC                       | No               | Yes (Tarjan / Kosaraju) |
| Cycle detection           | Yes (in undirected) | Yes (general)  |
| Memory (worst)            | O(V) (queue can be wide) | O(V) (recursion depth) |
