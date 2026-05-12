# 07 — Dijkstra & Bellman-Ford: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** Which shortest-path algorithm tolerates negative edge weights?

A. Dijkstra
B. BFS
C. Bellman-Ford
D. Both A and C

---

**Q2.** Dijkstra's algorithm requires the following property of edge weights:

A. All weights are equal.
B. All weights are integers.
C. All weights are non-negative.
D. All weights are strictly positive.

---

**Q3.** The time complexity of Dijkstra with a **binary min-heap** is:

A. O(V)
B. O(V²)
C. O((V + E) log V)
D. O(V · E)

---

**Q4.** The time complexity of Bellman-Ford is:

A. O(V + E)
B. O(V log V)
C. O(V · E)
D. O(V²)

---

**Q5.** Bellman-Ford performs exactly how many edge-relaxation iterations (before the final detection pass)?

A. V
B. V − 1
C. E
D. log V

---

**Q6.** *On this iteration*: Dijkstra has just extracted vertex `2` with `dist[2] = 1`. Edge `2 → 3` has weight 5, current `dist[3] = ∞`. After relaxation, `dist[3]` becomes:

A. 1
B. 5
C. 6
D. ∞

---

**Q7.** If a graph has a **negative cycle** reachable from the source, Bellman-Ford:

A. Returns infinite distances for all vertices.
B. Returns the shortest distance ignoring the cycle.
C. Detects the cycle on the V-th relaxation pass and reports it.
D. Runs forever.

---

**Q8.** Dijkstra's algorithm using an **array** (linear scan) instead of a heap runs in:

A. O(V + E)
B. O(V²)
C. O(V · E)
D. O(E log V)

---

**Q9.** Which algorithm is more appropriate for dense graphs (E ~ V²) with non-negative weights?

A. Bellman-Ford
B. Dijkstra with a binary heap
C. Dijkstra with an array (simple linear scan)
D. BFS

---

**Q10.** Which classic real-world routing protocol uses a Bellman-Ford-like algorithm because edges arrive over time from neighbors?

A. RIP (Routing Information Protocol)
B. OSPF (Open Shortest Path First)
C. BGP (Border Gateway Protocol)
D. ARP (Address Resolution Protocol)

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | C | Dijkstra requires non-negative; BFS only works for unweighted.                          |
| 2  | C | Non-negative is the requirement; zero is fine.                                          |
| 3  | C | Standard analysis.                                                                      |
| 4  | C | V−1 passes × E edges each.                                                              |
| 5  | B | V−1 passes is sufficient (longest simple path has at most V−1 edges).                   |
| 6  | C | dist[2] + 5 = 1 + 5 = 6.                                                                |
| 7  | C | The Vth (cycle-check) pass can still relax → cycle present.                             |
| 8  | B | Linear scan PQ.                                                                         |
| 9  | C | O(V²) ≤ O(E log V) when E = Θ(V²) → array Dijkstra is preferable for dense graphs.       |
| 10 | A | RIP uses distance-vector ≈ Bellman-Ford.                                                |
