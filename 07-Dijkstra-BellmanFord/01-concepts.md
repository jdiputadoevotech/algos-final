# 07 — Dijkstra & Bellman-Ford: Concepts

Both are **single-source shortest-path (SSSP)** algorithms: given a source vertex `s`, compute the minimum-weight path from `s` to every other vertex.

## Edge relaxation — the shared primitive

```
RELAX(u, v, w):
  if dist[v] > dist[u] + w(u, v):
      dist[v] = dist[u] + w(u, v)
      pred[v] = u
```

If you've found a shorter way to reach `v` by going through `u`, take it. Every SSSP algorithm is built on this operation; they differ in **the order** they relax edges.

---

## Dijkstra's algorithm

Works on graphs with **non-negative** edge weights.

### Idea

Greedily "settle" the closest unvisited vertex. Once settled, its distance is final.

### Algorithm

```
DIJKSTRA(G, s):
  for each v: dist[v] = ∞, pred[v] = NIL
  dist[s] = 0
  PQ = all vertices, keyed by dist[]
  while PQ not empty:
    u = extract-min(PQ)
    for each edge (u, v) of weight w:
      RELAX(u, v, w)
      decrease-key(PQ, v)
```

### Why it requires non-negative weights

Once a vertex `u` is extracted from the min-priority queue, we declare its `dist[u]` final. This is only safe if no later path can be shorter — i.e., no negative edge can "rescue" a worse path. With a negative edge anywhere, the greedy choice can be wrong.

### Variants by data structure

| PQ data structure   | Time complexity         |
| ------------------- | ----------------------- |
| Array (linear scan) | O(V²)                   |
| Binary min-heap     | O((V + E) log V)        |
| Fibonacci heap      | O(E + V log V) — theoretical, rarely faster in practice |

---

## Bellman-Ford algorithm

Works on graphs with **any real-valued** edge weights, including negative — and **detects negative cycles** reachable from `s`.

### Idea

Relax **every edge** `V − 1` times. After `i` iterations, `dist[v]` reflects the shortest path using at most `i` edges. After `V − 1` iterations, all shortest paths (which use at most `V − 1` edges in a graph with `V` vertices) are correct.

### Algorithm

```
BELLMAN-FORD(G, s):
  for each v: dist[v] = ∞, pred[v] = NIL
  dist[s] = 0
  for i = 1 to V − 1:
    for each edge (u, v) of weight w:
      RELAX(u, v, w)
  for each edge (u, v) of weight w:
    if dist[v] > dist[u] + w: NEGATIVE CYCLE DETECTED
```

The final pass — if any edge can still be relaxed — proves a negative cycle is reachable from `s`.

---

## Negative weights vs. negative cycles

- **Negative weights** are fine as long as no cycle has negative total weight. Bellman-Ford handles them.
- **Negative cycles**: shortest paths are undefined (you can loop arbitrarily many times to decrease cost). Bellman-Ford **detects** them but does not return shortest distances if one exists reachable from `s`.

---

## When to use which

| Situation                                    | Algorithm     | Why                            |
| -------------------------------------------- | ------------- | ------------------------------ |
| All weights non-negative                      | **Dijkstra**  | Much faster.                   |
| Some negative weights, no negative cycle      | **Bellman-Ford** | Dijkstra fails here.        |
| Need to detect a negative cycle              | **Bellman-Ford** | Built-in detection.          |
| Edges arrive online / distributed (network)  | Bellman-Ford  | Used in RIP, distance-vector routing. |

---

## Key exam terms

- **Single-source shortest path (SSSP)**: shortest paths from one fixed source to all others.
- **All-pairs shortest path (APSP)**: shortest paths between every pair — covered by Floyd-Warshall / Johnson's.
- **Relaxation**: the update primitive `dist[v] = min(dist[v], dist[u] + w(u,v))`.
- **Priority queue**: heap used by Dijkstra to extract closest unsettled vertex.
- **Negative cycle**: cycle whose edge weights sum to a negative number — breaks the notion of shortest path.
- **Settled / finalized**: vertex whose final distance has been determined (Dijkstra).
