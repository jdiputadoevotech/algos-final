# 08 — Floyd-Warshall & Johnson's: Concepts

Both algorithms solve the **all-pairs shortest paths (APSP)** problem: find the shortest path between **every pair** of vertices in a weighted graph.

## Floyd-Warshall

A **dynamic programming** algorithm. Beautifully short — three nested loops.

### Idea

Let `dp[k][i][j]` = length of the shortest path from `i` to `j` that uses **only vertices `1..k` as intermediates**.

Recurrence:
```
dp[k][i][j] = min(
    dp[k-1][i][j],                            // don't use vertex k as intermediate
    dp[k-1][i][k] + dp[k-1][k][j]             // use it
)
```

Base case: `dp[0][i][j] = w(i, j)` (the original edge weight, or ∞ if no edge; 0 for i == j).

Answer: `dp[V][i][j]` for all pairs `(i, j)`.

### Space optimization

The recurrence depends only on level `k − 1`, so we can collapse the 3D table to a single 2D matrix `D[i][j]` updated in place — provided we iterate `k` in the outer loop:

```
for k from 1 to V:
  for i from 1 to V:
    for j from 1 to V:
      if D[i][k] + D[k][j] < D[i][j]:
        D[i][j] = D[i][k] + D[k][j]
```

### Properties

- Handles **negative weights** (as long as there's no negative cycle).
- **Detects negative cycle**: after running, if `D[i][i] < 0` for any `i`, a negative cycle is reachable.
- Naturally outputs the **full distance matrix**, not just from one source.

### When to use

- **Dense** graphs where E ≈ V².
- Small V (V ≤ a few hundred), where O(V³) is acceptable.
- When you genuinely need every pair (e.g., game-map precomputation, transit closures).

---

## Johnson's algorithm

A clever combination: **Bellman-Ford reweighting + Dijkstra from every vertex**.

### Idea

Dijkstra is much faster than Bellman-Ford **per source**, but Dijkstra can't handle negative edges. Johnson's trick: **reweight** every edge so all new weights are non-negative — then run Dijkstra `V` times.

### Algorithm

1. **Add a new dummy vertex `q`** with a zero-weight edge `q → v` for every existing vertex `v`. (Does not alter any actual shortest path between original vertices.)
2. **Run Bellman-Ford from `q`** to compute `h[v]` = shortest distance from `q` to `v`.
   - If Bellman-Ford detects a negative cycle, **abort** — APSP is undefined.
3. **Reweight each edge** `(u, v, w)` to `w'(u, v) = w + h[u] − h[v]`. (Claim: w' ≥ 0 for every edge.)
4. **Run Dijkstra from every original vertex** using the new weights — call this `d'(u, v)`.
5. **Recover original distance**: `d(u, v) = d'(u, v) − h[u] + h[v]`.

### Why w' ≥ 0

By the triangle inequality on shortest paths from `q`: `h[v] ≤ h[u] + w`. Rearranging: `w + h[u] − h[v] ≥ 0`. ✓

### Why d(u,v) = d'(u,v) − h[u] + h[v]

For any path `u = v₀ → v₁ → … → vₖ = v`, the reweighted length telescopes:
```
sum w'(vᵢ, vᵢ₊₁) = sum (w(vᵢ, vᵢ₊₁) + h[vᵢ] − h[vᵢ₊₁])
                 = sum w(vᵢ, vᵢ₊₁) + h[u] − h[v]
```
So `d'(u,v) = d(u,v) + h[u] − h[v]`, i.e. `d(u,v) = d'(u,v) − h[u] + h[v]`.

### When to use

- **Sparse** graphs (E ≪ V²) — Johnson's is asymptotically faster than Floyd-Warshall.
- Graphs with negative weights (but no negative cycle).

---

## Side-by-side

| Property               | Floyd-Warshall         | Johnson's                   |
| ---------------------- | ---------------------- | --------------------------- |
| Approach               | Bottom-up DP           | Reweight + V Dijkstras      |
| Negative edges?        | Yes                    | Yes                         |
| Negative cycles?       | **Detects**            | **Detects** (via Bellman-Ford step) |
| Time                   | O(V³)                  | O(V² log V + V·E)           |
| Space                  | O(V²)                  | O(V²)                       |
| Best for               | **Dense** graphs       | **Sparse** graphs           |
| Code complexity        | Very short             | Long (multiple sub-algorithms) |

### Crossover

`Johnson < Floyd-Warshall` when `V² log V + V·E < V³`, i.e. roughly when `E ≪ V² / log V`.

For E ≈ V (very sparse): Johnson's is O(V² log V) — much faster than V³.
For E ≈ V² (dense): both are O(V³), and Floyd-Warshall has a smaller constant.

---

## Common exam terms

- **All-pairs shortest path (APSP)**: shortest paths between every pair.
- **Intermediate vertex**: a vertex on the interior of a path, not its endpoints.
- **Reweighting** (Johnson): assigning new non-negative weights using a potential function `h`.
- **Negative cycle detection**: Floyd-Warshall via diagonal; Johnson's via the Bellman-Ford preprocessing step.
- **Transitive closure**: a 0/1 simpler version of Floyd-Warshall (replace `min` with logical OR; weights with reachability bits).
