# Master Complexity Cheatsheet

One-glance reference for the night before the exam. `n` = number of elements/nodes, `V` = vertices, `E` = edges, unless specified.

---

## 1. AVL and BST

| Operation       | BST (avg)  | BST (worst) | AVL (worst) | Notes                                            |
| --------------- | ---------- | ----------- | ----------- | ------------------------------------------------ |
| Search          | O(log n)   | O(n)        | O(log n)    | BST degenerates when keys arrive sorted          |
| Insert          | O(log n)   | O(n)        | O(log n)    | AVL adds ≤ 2 rotations after insert              |
| Delete          | O(log n)   | O(n)        | O(log n)    | AVL may rebalance up the path → O(log n) rotations |
| In-order walk   | O(n)       | O(n)        | O(n)        | Yields sorted order                              |
| Space           | O(n)       | O(n)        | O(n)        | AVL stores height/balance factor per node        |

**When to use:** BST for simple ordered storage; AVL when you need guaranteed O(log n) and lookups dominate (stricter balance than RB).

---

## 2. Dynamic Programming

| Problem                | Time         | Space        | Notes                                                |
| ---------------------- | ------------ | ------------ | ---------------------------------------------------- |
| Fibonacci (memo/tab)   | O(n)         | O(n) → O(1)  | Tabulation can drop to O(1) with two rolling vars    |
| 0/1 Knapsack           | O(n·W)       | O(n·W)       | Pseudo-polynomial in W (capacity)                    |
| LCS                    | O(m·n)       | O(m·n)       | Can reduce to O(min(m,n)) with rolling row           |
| Coin Change (min coins)| O(n·amount)  | O(amount)    | Unbounded: each coin can be reused                   |

**When to use:** Problem has *optimal substructure* + *overlapping subproblems*. Top-down = memo (recursive + cache); bottom-up = tabulation (loops over a table).

---

## 3. Skip List

| Operation | Expected | Worst (rare) | Space      | Notes                                  |
| --------- | -------- | ------------ | ---------- | -------------------------------------- |
| Search    | O(log n) | O(n)         | O(n) avg   | Probabilistic — worst case is unlikely |
| Insert    | O(log n) | O(n)         | O(n) avg   | Coin flip to decide level              |
| Delete    | O(log n) | O(n)         | O(n) avg   |                                        |

**When to use:** Concurrent sorted-set use cases or when you want O(log n) without the bookkeeping of a balanced BST. Easier to implement than RB/AVL.

---

## 4. Red-Black Trees

| Operation | Time     | Space | Notes                                                       |
| --------- | -------- | ----- | ----------------------------------------------------------- |
| Search    | O(log n) | O(n)  | Height ≤ 2·log₂(n+1)                                        |
| Insert    | O(log n) | O(n)  | ≤ 2 rotations + recolorings up the path                     |
| Delete    | O(log n) | O(n)  | ≤ 3 rotations + recolorings                                 |

**Properties (memorize):**
1. Every node is red or black.
2. Root is black.
3. Every leaf (NIL) is black.
4. A red node's children are black (no two reds in a row).
5. Every root-to-leaf path has the same number of black nodes (black-height).

**When to use:** General-purpose ordered map (e.g. C++ `std::map`, Java `TreeMap`). Looser balance than AVL → faster insert/delete, slightly slower lookup.

---

## 5. B / B* / B+ Trees

For a B-tree of order `m` (max `m` children per node), with `n` keys:

| Operation | Time          | Space | Notes                                          |
| --------- | ------------- | ----- | ---------------------------------------------- |
| Search    | O(log_m n)    | O(n)  | log base m → very flat tree                    |
| Insert    | O(log_m n)    | O(n)  | Split full nodes on the way down or up         |
| Delete    | O(log_m n)    | O(n)  | Merge / redistribute on underflow              |

**Variants:**
- **B-tree**: data stored in both internal nodes and leaves.
- **B+ tree**: data only in leaves; leaves linked in a list for fast range scans.
- **B*-tree**: nodes kept ≥ 2/3 full (vs. 1/2 for B-tree) — splits delayed by redistributing with a sibling first.

**When to use:** Disk-backed indexes (databases, filesystems) — minimize disk reads by maximizing fan-out.

---

## 6. DFS, BFS, Topological Sort

| Algorithm        | Time         | Space (aux)  | Notes                                          |
| ---------------- | ------------ | ------------ | ---------------------------------------------- |
| BFS              | O(V + E)     | O(V)         | Queue. Shortest path in *unweighted* graphs.   |
| DFS              | O(V + E)     | O(V)         | Stack (or recursion). Pre/post-order timestamps. |
| Topological sort | O(V + E)     | O(V)         | DAG only. Two methods: Kahn's (BFS in-degree), or DFS post-order reversed. |

**When to use:**
- BFS → unweighted shortest paths, level-order traversal.
- DFS → cycle detection, SCCs, topo sort, path existence.
- Topo sort → scheduling, build-system order, course prerequisites.

---

## 7. Dijkstra and Bellman-Ford

| Algorithm     | Time                    | Space  | Handles negative edges? | Detects negative cycle? |
| ------------- | ----------------------- | ------ | ----------------------- | ----------------------- |
| Dijkstra (array) | O(V²)                | O(V)   | **No**                  | No                      |
| Dijkstra (min-heap) | O((V + E) log V)  | O(V)   | **No**                  | No                      |
| Bellman-Ford  | O(V · E)                | O(V)   | **Yes**                 | **Yes**                 |

**When to use:**
- Dijkstra → non-negative weights, single-source shortest path. Faster.
- Bellman-Ford → negative weights allowed, or you need to detect a negative cycle.

---

## 8. Floyd-Warshall and Johnson's

| Algorithm        | Time              | Space   | Handles negative edges? | Best for            |
| ---------------- | ----------------- | ------- | ----------------------- | ------------------- |
| Floyd-Warshall   | O(V³)             | O(V²)   | **Yes** (no neg cycle)  | Dense graphs        |
| Johnson's        | O(V² log V + V·E) | O(V²)   | **Yes** (no neg cycle)  | **Sparse** graphs   |

Both compute **all-pairs shortest paths**. Johnson's = Bellman-Ford reweighting + Dijkstra from each vertex.

---

## Big-O quick refresher

`O(1) < O(log n) < O(√n) < O(n) < O(n log n) < O(n²) < O(n³) < O(2ⁿ) < O(n!)`

| Notation | Meaning             |
| -------- | ------------------- |
| O(f)     | Upper bound         |
| Ω(f)     | Lower bound         |
| Θ(f)     | Tight bound (both)  |
| o(f)     | Strictly less than  |
| ω(f)     | Strictly greater    |
