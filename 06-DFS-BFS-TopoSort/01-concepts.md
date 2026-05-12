# 06 — DFS, BFS, Topological Sort: Concepts

## Graph representation refresher

- **Adjacency list**: `adj[u]` = list of `u`'s neighbors. Space O(V + E), great for sparse graphs.
- **Adjacency matrix**: `mat[u][v] = 1` if edge `u→v`. Space O(V²), great for dense graphs and O(1) edge-existence queries.

For DFS/BFS/topo-sort we usually use adjacency lists.

---

## Breadth-First Search (BFS)

Explores vertices in **order of increasing distance** from the source. Uses a **FIFO queue**.

```
BFS(s):
  mark s visited; dist[s] = 0
  enqueue s
  while queue not empty:
    u = dequeue
    for each neighbor v of u:
      if v not visited:
        mark v visited
        dist[v] = dist[u] + 1
        parent[v] = u
        enqueue v
```

Yields a **BFS tree** rooted at `s`. In an **unweighted** graph, `dist[v]` is the **shortest-path distance** from `s` to `v`.

### When to use BFS
- Shortest paths in unweighted graphs.
- Level-order traversal (e.g., level of each employee in an org chart).
- Find any path between two nodes.
- Detect bipartiteness (alternate-coloring on BFS layers).

---

## Depth-First Search (DFS)

Explores as deep as possible before backtracking. Naturally **recursive** (or uses an explicit stack).

```
DFS(s):
  visited[s] = true
  time++; discover[s] = time
  for each neighbor v of s:
    if not visited[v]:
      parent[v] = s
      DFS(v)
  time++; finish[s] = time
```

The `discover[]` / `finish[]` timestamps give powerful structural info:
- **Tree edges**: `u → v` discovered for the first time during DFS.
- **Back edges**: `u → v` where `v` is an ancestor of `u` in the DFS tree → **cycle**.
- **Forward edges**: `u → v` where `v` is a non-tree descendant of `u`.
- **Cross edges**: edges between different DFS subtrees.

### When to use DFS
- Cycle detection (back edges).
- Topological sorting (post-order).
- Finding strongly connected components (Tarjan / Kosaraju).
- Solving mazes / puzzles via backtracking.
- Checking path existence.

---

## Topological Sort

A **linear ordering** of the vertices of a **directed acyclic graph (DAG)** such that for every edge `u → v`, `u` comes before `v`.

Only DAGs have topological orderings; any cycle prevents one.

### Method 1: Kahn's algorithm (BFS-style)

1. Compute **in-degree** of every vertex.
2. Initialize a queue with all vertices of in-degree 0.
3. While queue not empty:
   a. Dequeue `u`; append `u` to the output.
   b. For each neighbor `v`: decrement `in[v]`; if `in[v] == 0`, enqueue `v`.
4. If the output has fewer than `V` vertices, the graph has a cycle.

### Method 2: DFS post-order

1. Run DFS from every unvisited vertex.
2. Each time a vertex **finishes** (post-order), push it onto a stack.
3. When DFS completes, pop the stack — that's the topological order.

Both are O(V + E).

### When to use which
- **Kahn's** is iterative, easy to detect cycles (output size < V), produces a "natural" ordering (process whatever's ready).
- **DFS post-order** is shorter to code if you already have a DFS, and gives extra info (finish times → useful for SCCs).

---

## Cycle detection

- **Undirected graph**: DFS — a back edge to any ancestor (other than the immediate parent) means a cycle.
- **Directed graph**: DFS with three colors:
  - WHITE: not visited yet
  - GRAY: currently in recursion stack
  - BLACK: fully processed
  - Finding a GRAY neighbor while exploring = back edge = **cycle**.

---

## Common exam terms

- **Source vertex (s)**: starting point of BFS/DFS.
- **Discovery time, finish time**: DFS timestamps.
- **In-degree, out-degree**: incoming/outgoing edge count.
- **DAG**: Directed Acyclic Graph.
- **SCC**: Strongly Connected Component (every vertex reachable from every other within it).
