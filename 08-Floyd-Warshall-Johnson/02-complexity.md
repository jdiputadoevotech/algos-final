# 08 — Floyd-Warshall & Johnson's: Complexity

`V` = vertices, `E` = edges.

## Floyd-Warshall

| Resource | Cost   | Notes                         |
| -------- | ------ | ----------------------------- |
| Time     | **O(V³)** | Three nested loops over V. |
| Space    | O(V²)  | One V×V distance matrix.      |
| Negative edges | Yes (if no negative cycle) | |
| Detects negative cycle | Yes (D[i][i] < 0 after running) | |

The constant factor is tiny — it's just an add, compare, and assign in the inner loop. **For dense graphs Floyd-Warshall often beats Johnson's despite Johnson's better asymptotic.**

## Johnson's

| Step                          | Cost                  | Notes                            |
| ----------------------------- | --------------------- | -------------------------------- |
| Add dummy vertex q            | O(V)                  |                                  |
| Bellman-Ford from q           | O(V · E)              | Detects negative cycle.          |
| Reweight all edges            | O(E)                  | O(1) per edge.                   |
| Dijkstra from each vertex (binary heap) | V · O((V + E) log V) = O(V² log V + V·E log V) | |
| Recover original distances     | O(V²)                 |                                  |
| **Total time**                | **O(V² log V + V · E)** (binary heap) | |
| **Total time (Fibonacci heap)** | O(V² log V + V · E) — same in standard analysis; some sources give O(V² log V + V·E) with Fib heap reducing further | |
| Space                          | O(V²)                 | distance matrix + h[]            |

### Why Johnson wins on sparse graphs

For E = Θ(V): Johnson = O(V² log V), Floyd-Warshall = O(V³). On sparse graphs, Johnson is roughly a factor of V / log V faster.

For E = Θ(V²): Johnson = O(V² log V + V³) = O(V³). Same as Floyd-Warshall, but with worse constants and more complex code.

## Side-by-side complexity

| Graph density        | Floyd-Warshall | Johnson's (binary heap) | Winner       |
| -------------------- | -------------- | ----------------------- | ------------ |
| Sparse (E = V)       | O(V³)          | O(V² log V)             | Johnson      |
| Medium (E = V·√V)    | O(V³)          | O(V² log V + V^(2.5))   | Johnson      |
| Dense (E = V²)       | O(V³)          | O(V³ log V) ish         | Floyd-Warshall (constants) |

## Comparison with other shortest-path algorithms

| Algorithm        | Source       | Neg edges | Neg cycle detect | Time              |
| ---------------- | ------------ | --------- | ---------------- | ----------------- |
| BFS              | Single       | unweighted| No              | O(V + E)          |
| Dijkstra (heap)  | Single       | No        | No              | O((V + E) log V)  |
| Bellman-Ford     | Single       | **Yes**   | **Yes**         | O(V · E)          |
| Floyd-Warshall   | **All pairs**| **Yes**   | **Yes**         | O(V³)             |
| Johnson's        | **All pairs**| **Yes**   | **Yes**         | O(V² log V + V·E) |
