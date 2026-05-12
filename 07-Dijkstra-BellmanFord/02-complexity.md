# 07 — Dijkstra & Bellman-Ford: Complexity

`V` = vertices, `E` = edges.

## Dijkstra

| Priority queue        | Time                   | Space  | Notes                              |
| --------------------- | ---------------------- | ------ | ---------------------------------- |
| Simple array          | O(V²)                  | O(V)   | Good for **dense** graphs (E ~ V²) |
| Binary min-heap       | **O((V + E) log V)**   | O(V)   | Standard choice for sparse graphs  |
| Fibonacci heap        | O(E + V log V)         | O(V)   | Theoretical optimum; rarely used   |

### Why O((V + E) log V) with a heap

- Each **extract-min** is O(log V); done V times → O(V log V).
- Each **decrease-key / relax** is O(log V); done at most once per edge → O(E log V).
- Total: O((V + E) log V).

### Why O(V²) with an array

- Each "extract-min" scans the array → O(V).
- Done V times → O(V²).
- Edge relaxations are O(1) each, total O(E). Dominated by O(V²) unless `E ≪ V`.

For **dense** graphs (E = Θ(V²)), `V²` beats `E log V`, so the array version is preferred.

## Bellman-Ford

| Step                | Time        | Notes                                |
| ------------------- | ----------- | ------------------------------------ |
| V − 1 relaxation passes | O(V · E) | Each pass relaxes every edge once.   |
| Final cycle-check pass | O(E)     | One more sweep over all edges.       |
| **Total**           | **O(V · E)** | O(V³) on a dense graph.              |

| Space | O(V) | dist[] + pred[] arrays. |

## Comparison

| Property                | Dijkstra (heap)     | Bellman-Ford   |
| ----------------------- | ------------------- | -------------- |
| Time                    | O((V + E) log V)    | O(V · E)       |
| Negative edges?         | **No**              | **Yes**        |
| Negative-cycle detection? | No                | **Yes**        |
| Output                  | dist[], pred[]      | dist[], pred[] (or NEG-CYCLE flag) |
| Best for                | Non-negative weights | Negative weights / cycle detection |

## A common exam pitfall

> *"Can Dijkstra handle a graph where all edges are non-negative except one edge with weight 0?"*

Yes — 0 is non-negative. **Dijkstra requires `w ≥ 0`**, not `w > 0`.

> *"Can Dijkstra handle a graph with a single negative edge but no negative cycles?"*

**No — Dijkstra can return wrong answers.** Use Bellman-Ford instead.
