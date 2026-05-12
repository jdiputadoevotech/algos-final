# 07 — Dijkstra & Bellman-Ford: Worked Traces

## Sample graph (directed, non-negative weights)

```
Vertices: 0..4
Edges (u, v, w):
  0 → 1 (4)
  0 → 2 (1)
  1 → 3 (1)
  2 → 1 (2)
  2 → 3 (5)
  3 → 4 (3)
```

Drawing:
```
       4
   0 ─────→ 1
   │        │
 1 │        │ 1
   ↓        ↓
   2 ─────→ 3 ──→ 4
       5    3
   (2→1 has weight 2)
```

---

## Trace 1 — Dijkstra from source 0

`dist[]` starts as `[0, ∞, ∞, ∞, ∞]`. Settled set starts empty.

```
Iter 1:
  Extract-min from unsettled: 0 (dist=0). Settle 0.
  Relax edges out of 0:
    0→1 (4): dist[1] was ∞ → 0+4 = 4. UPDATE.
    0→2 (1): dist[2] was ∞ → 0+1 = 1. UPDATE.
  dist = [0, 4, 1, ∞, ∞]   settled = {0}

Iter 2:
  Extract-min from unsettled: 2 (dist=1). Settle 2.
  Relax edges out of 2:
    2→1 (2): dist[1] was 4 → 1+2 = 3. UPDATE.
    2→3 (5): dist[3] was ∞ → 1+5 = 6. UPDATE.
  dist = [0, 3, 1, 6, ∞]   settled = {0, 2}

Iter 3:
  Extract-min from unsettled: 1 (dist=3). Settle 1.
  Relax edges out of 1:
    1→3 (1): dist[3] was 6 → 3+1 = 4. UPDATE.
  dist = [0, 3, 1, 4, ∞]   settled = {0, 2, 1}

Iter 4:
  Extract-min from unsettled: 3 (dist=4). Settle 3.
  Relax edges out of 3:
    3→4 (3): dist[4] was ∞ → 4+3 = 7. UPDATE.
  dist = [0, 3, 1, 4, 7]   settled = {0, 2, 1, 3}

Iter 5:
  Extract-min from unsettled: 4 (dist=7). Settle 4. No outgoing edges.
  dist = [0, 3, 1, 4, 7]   settled = {0, 2, 1, 3, 4}
```

**Final distances**: `[0, 3, 1, 4, 7]`. Shortest path 0→4 has length 7 (via 0→2→1→3→4).

---

## Trace 2 — Bellman-Ford on the same graph

Edges (process in this fixed order): `(0,1,4), (0,2,1), (1,3,1), (2,1,2), (2,3,5), (3,4,3)`.

`dist[] = [0, ∞, ∞, ∞, ∞]`.

### Iteration 1 (relax every edge once)

```
edge (0,1,4): dist[1] ∞ → min(∞, 0+4) = 4
edge (0,2,1): dist[2] ∞ → min(∞, 0+1) = 1
edge (1,3,1): dist[3] ∞ → min(∞, 4+1) = 5
edge (2,1,2): dist[1] 4 → min(4, 1+2) = 3   UPDATE
edge (2,3,5): dist[3] 5 → min(5, 1+5) = 5   (no change)
edge (3,4,3): dist[4] ∞ → min(∞, 5+3) = 8
```

dist after iter 1: `[0, 3, 1, 5, 8]`

### Iteration 2

```
edge (0,1,4): dist[1] 3 → min(3, 0+4) = 3  (no change)
edge (0,2,1): dist[2] 1 → min(1, 0+1) = 1  (no change)
edge (1,3,1): dist[3] 5 → min(5, 3+1) = 4  UPDATE
edge (2,1,2): dist[1] 3 → min(3, 1+2) = 3  (no change)
edge (2,3,5): dist[3] 4 → min(4, 1+5) = 4  (no change)
edge (3,4,3): dist[4] 8 → min(8, 4+3) = 7  UPDATE
```

dist after iter 2: `[0, 3, 1, 4, 7]`

### Iterations 3, 4 (V−1 = 4 iterations total)

No further changes. We could detect this and exit early (an optimization), but the worst case takes V−1 passes.

### Final cycle-check pass

Sweep all edges again — none can be relaxed → **no negative cycle reachable** from source.

**Final distances**: `[0, 3, 1, 4, 7]` — same as Dijkstra. ✓

---

## Trace 3 — Bellman-Ford detects a negative cycle

Modify graph: add edge `4 → 1` with weight `-10`.

After iteration 1+: distances keep dropping each pass because the cycle `1 → 3 → 4 → 1` has weight `1 + 3 + (−10) = −6`.

After V − 1 = 4 iterations, run cycle-check pass:
```
For edge (4, 1, -10):
  dist[4] was, say, -3. Check: dist[1] > dist[4] + (-10)?
  e.g. dist[1] = -8 > -3 + (-10) = -13?  Yes → can still relax → NEGATIVE CYCLE.
```

Reported: **Negative cycle reachable from source.** Halt.

---

## How to answer *"on this iteration..."* shortest-path questions

For Dijkstra:
1. State the **unsettled vertex with smallest dist** — it gets extracted now.
2. State its **dist value** (final once extracted).
3. For each outgoing edge `(u, v, w)`: compute `dist[u] + w` and compare to current `dist[v]`.
4. State whether **dist[v] is updated** and what its new value is.

For Bellman-Ford:
1. State **which iteration / pass** we're in.
2. State the **edge currently being relaxed** in the canonical edge list order.
3. Compute the relaxation; report **update / no-change**.
4. After all V−1 passes, run the **detection pass** and report cycle status.
