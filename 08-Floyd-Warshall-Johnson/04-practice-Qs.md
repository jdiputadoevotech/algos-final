# 08 — Floyd-Warshall & Johnson's: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** Floyd-Warshall solves which problem?

A. Single-source shortest paths.
B. Minimum spanning tree.
C. All-pairs shortest paths.
D. Maximum flow.

---

**Q2.** Time complexity of Floyd-Warshall:

A. O(V + E)
B. O(V²)
C. O(V³)
D. O(V · E)

---

**Q3.** *On this iteration*: Floyd-Warshall is at `k = 2`, checking `D[1][3]`. Current `D[1][3] = 10`, `D[1][2] = 4`, `D[2][3] = 3`. What happens?

A. No change; D[1][3] stays at 10.
B. D[1][3] becomes 7 (= 4 + 3).
C. D[1][3] becomes 4.
D. D[1][3] becomes ∞.

---

**Q4.** Floyd-Warshall detects a negative cycle by checking:

A. Whether any edge has negative weight.
B. Whether D[i][i] < 0 for some i after running.
C. Whether the diagonal is all 0.
D. Whether any D[i][j] is negative.

---

**Q5.** Johnson's algorithm reweights edges so that:

A. All weights become 1.
B. All weights become non-negative.
C. The total weight is minimized.
D. Negative cycles are introduced.

---

**Q6.** Which sub-algorithm does Johnson's use to compute the **reweighting potentials** `h[v]`?

A. Dijkstra
B. BFS
C. Bellman-Ford
D. DFS

---

**Q7.** Why does Johnson's beat Floyd-Warshall on **sparse** graphs?

A. Johnson's avoids the V³ inner loop; with binary heap it runs in O(V² log V + V·E), which is much smaller when E ≪ V².
B. Johnson's uses less memory.
C. Floyd-Warshall doesn't work on sparse graphs.
D. Johnson's is simpler to implement.

---

**Q8.** A graph has `V = 1000`, `E = 1000` (sparse). Approximately how many operations does Floyd-Warshall do vs Johnson's?

A. Floyd: 10⁹; Johnson: 10⁷ — Johnson wins.
B. Floyd: 10⁶; Johnson: 10⁶ — tie.
C. Floyd: 10³; Johnson: 10⁹ — Floyd wins.
D. They are always identical.

---

**Q9.** After Johnson's reweighting, what is recovered as the **original** shortest distance `d(u, v)`?

A. `d'(u, v)` (the reweighted shortest distance)
B. `d'(u, v) − h[u] + h[v]`
C. `d'(u, v) + h[u] − h[v]`
D. `d'(u, v) · h[u] / h[v]`

---

**Q10.** Which of the following best summarizes when to choose Floyd-Warshall over Johnson's?

A. Always — Floyd is always faster.
B. When the graph is dense and V is small (e.g., V ≤ a few hundred); code is short and constants tiny.
C. When the graph has negative cycles.
D. When you only need single-source distances.

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | C | APSP.                                                                                   |
| 2  | C | Three nested loops over V.                                                              |
| 3  | B | `D[1][2] + D[2][3] = 4 + 3 = 7 < 10` → update.                                            |
| 4  | B | A negative diagonal means a cycle through that vertex has negative weight.              |
| 5  | B | Reweighting trick to make Dijkstra applicable.                                          |
| 6  | C | Bellman-Ford from the dummy vertex.                                                     |
| 7  | A | Asymptotic gain on sparse graphs.                                                       |
| 8  | A | Floyd-Warshall = V³ = 10⁹; Johnson = V² log V + V·E ≈ 10⁶ · 10 + 10⁶ ≈ 10⁷.              |
| 9  | B | Standard recovery formula.                                                              |
| 10 | B | Dense + small V → Floyd-Warshall wins on simplicity and constant factor.                |
