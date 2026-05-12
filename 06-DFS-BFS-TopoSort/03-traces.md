# 06 — DFS, BFS, Topo Sort: Worked Traces

## Sample graph (directed)

Vertices: `0, 1, 2, 3, 4, 5`. Edges:

```
0 → 1
0 → 2
1 → 3
2 → 3
2 → 4
3 → 5
4 → 5
```

Visually:
```
       0
      / \
     1   2
     |   |\
     |   | \
     3   3  4
      \ / \ /
       5   5
```

Adjacency lists (smallest-first):
```
adj[0] = [1, 2]
adj[1] = [3]
adj[2] = [3, 4]
adj[3] = [5]
adj[4] = [5]
adj[5] = []
```

---

## Trace 1 — BFS from source 0

```
Iteration 0: enqueue 0. visited = {0}. dist[0] = 0.
Queue: [0]

Iteration 1: dequeue 0. Neighbors: 1, 2.
  - 1 unvisited → mark, dist[1]=1, enqueue.
  - 2 unvisited → mark, dist[2]=1, enqueue.
Queue: [1, 2]

Iteration 2: dequeue 1. Neighbors: 3.
  - 3 unvisited → mark, dist[3]=2, enqueue.
Queue: [2, 3]

Iteration 3: dequeue 2. Neighbors: 3, 4.
  - 3 already visited → skip.
  - 4 unvisited → mark, dist[4]=2, enqueue.
Queue: [3, 4]

Iteration 4: dequeue 3. Neighbors: 5.
  - 5 unvisited → mark, dist[5]=3, enqueue.
Queue: [4, 5]

Iteration 5: dequeue 4. Neighbors: 5.
  - 5 already visited → skip.
Queue: [5]

Iteration 6: dequeue 5. No neighbors.
Queue: []  — done.
```

**Visit order**: `0, 1, 2, 3, 4, 5`.
**Distances**: `[0, 1, 1, 2, 2, 3]`.

---

## Trace 2 — DFS from source 0 (with timestamps)

Time starts at 0 and increments on every discover and finish.

```
DFS(0):  time=1, discover[0]=1
  Visit 1: discover[1]=2
    Visit 3: discover[3]=3
      Visit 5: discover[5]=4, no neighbors, finish[5]=5
    finish[3]=6
  finish[1]=7
  Visit 2: discover[2]=8
    Try 3: already visited (forward/cross edge)
    Visit 4: discover[4]=9
      Try 5: already visited (cross edge)
    finish[4]=10
  finish[2]=11
finish[0]=12
```

| Vertex | discover | finish |
| ------ | -------- | ------ |
| 0      | 1        | 12     |
| 1      | 2        | 7      |
| 2      | 8        | 11     |
| 3      | 3        | 6      |
| 4      | 9        | 10     |
| 5      | 4        | 5      |

**DFS visit order (discovery)**: 0, 1, 3, 5, 2, 4.

---

## Trace 3 — Topological sort via Kahn's algorithm

### Initial in-degrees
- 0: 0
- 1: 1 (from 0)
- 2: 1 (from 0)
- 3: 2 (from 1, 2)
- 4: 1 (from 2)
- 5: 2 (from 3, 4)

```
Iteration 1: in-degree 0 vertices: {0}. Queue: [0].
  Pop 0 → output. Decrement in-degree of 1 (→ 0) and 2 (→ 0). Enqueue both.
  Output: [0]   Queue: [1, 2]

Iteration 2: Pop 1 → output. Decrement in-degree of 3 (→ 1).
  Output: [0, 1]   Queue: [2]

Iteration 3: Pop 2 → output. Decrement in-degree of 3 (→ 0) and 4 (→ 0). Enqueue both.
  Output: [0, 1, 2]   Queue: [3, 4]

Iteration 4: Pop 3 → output. Decrement in-degree of 5 (→ 1).
  Output: [0, 1, 2, 3]   Queue: [4]

Iteration 5: Pop 4 → output. Decrement in-degree of 5 (→ 0). Enqueue 5.
  Output: [0, 1, 2, 3, 4]   Queue: [5]

Iteration 6: Pop 5 → output. No neighbors.
  Output: [0, 1, 2, 3, 4, 5]   Queue: []
```

**Topological order**: `0, 1, 2, 3, 4, 5`. (Other valid orders exist — e.g., `0, 2, 1, 4, 3, 5`.)

Output size = 6 = V → DAG (no cycle). ✓

---

## Trace 4 — Topological sort via DFS post-order

DFS finish times from Trace 2 give us a free topological sort: list vertices in **decreasing order of finish time**.

```
finish times: 5=5, 3=6, 1=7, 4=10, 2=11, 0=12
Decreasing:    0, 2, 4, 1, 3, 5
```

**Topological order from DFS**: `0, 2, 4, 1, 3, 5`. (Different from Kahn's, both valid.)

---

## Trace 5 — Cycle detection (directed, 3-color DFS)

Add edge `5 → 1` to the graph (making it cyclic).

```
DFS(0): visit 0 (GRAY), visit 1 (GRAY), visit 3 (GRAY), visit 5 (GRAY).
  At 5, examine neighbor 1. color[1] = GRAY → BACK EDGE → CYCLE DETECTED.
```

The cycle is `1 → 3 → 5 → 1`.

---

## How to answer *"on this iteration..."* graph questions

For BFS:
1. State the **queue contents** at this moment.
2. State the **vertex just dequeued**.
3. List its **neighbors** and which become newly visited.
4. State the resulting **queue** and the new **distance** values.

For DFS:
1. State the **current vertex** and the **recursion stack**.
2. State the **next neighbor being examined**.
3. Decide: unvisited → recurse; already visited → classify the edge.
4. After recursing, state the **finish time** of the just-completed call.

For topological sort (Kahn's):
1. State the **queue contents**.
2. State the **vertex popped**.
3. For each neighbor, **decrement in-degree**; enqueue if it hits 0.
4. Append the popped vertex to the **output list**.
