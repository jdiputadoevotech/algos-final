# 02 — Dynamic Programming: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** Which two properties must a problem have for DP to apply?

A. Greedy choice & overlapping subproblems
B. Optimal substructure & overlapping subproblems
C. Optimal substructure & disjoint subproblems
D. Greedy choice & optimal substructure

---

**Q2.** What is the time complexity of computing F(n) using memoization?

A. O(2ⁿ)
B. O(n²)
C. O(n)
D. O(log n)

---

**Q3.** In the 0/1 Knapsack recurrence `dp[i][w] = max(dp[i-1][w], dp[i-1][w-wᵢ] + vᵢ)`, the first term represents:

A. Taking item i
B. Skipping item i
C. The base case
D. The capacity constraint

---

**Q4.** *On this iteration*: filling the LCS table for X="ABC" and Y="ACB", you are computing `dp[2][3]` (X[2]='B', Y[3]='B'). What is the value?

A. `max(dp[1][3], dp[2][2])`
B. `dp[1][2] + 1`
C. `dp[2][2] + 1`
D. `dp[1][3] + 1`

---

**Q5.** Why is the 0/1 Knapsack DP called **pseudo-polynomial**?

A. It runs in polynomial time but uses polynomial extra space.
B. Its time is polynomial in W (capacity as a number), but exponential in the bit-length of W.
C. It only works for polynomial-size inputs.
D. The recurrence has polynomial depth.

---

**Q6.** Coins = {1, 5, 6, 9}, amount = 11. The DP minimum-coins answer is:

A. 2 (5 + 6)
B. 3 (5 + 5 + 1)
C. 3 (9 + 1 + 1)
D. 11 (eleven 1s)

---

**Q7.** Which of the following is **NOT** required for DP?

A. The problem has overlapping subproblems.
B. Subproblems can be ordered so each depends only on smaller subproblems.
C. The optimal solution can be built from optimal solutions of subproblems.
D. The objective function must be linear.

---

**Q8.** Top-down memoization differs from bottom-up tabulation primarily in:

A. Time complexity (memoization is faster)
B. Whether it caches results
C. Direction of computation (recursive vs iterative)
D. Whether it returns the optimal value

---

**Q9.** *On this iteration*: in coin change with coins {1, 3, 4}, while computing `dp[5]`, you look up:

A. dp[1], dp[2], dp[3]
B. dp[4], dp[2], dp[1]
C. dp[1], dp[0], dp[−1]
D. dp[5−1], dp[5−3], dp[5−4]

---

**Q10.** For LCS of two strings of length m and n, what is the **space-optimized** complexity?

A. O(m·n) time, O(m·n) space
B. O(m·n) time, O(min(m, n)) space
C. O(m + n) time, O(m + n) space
D. O(log(m·n)) time, O(1) space

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | B | The two definitional properties of DP.                                                  |
| 2  | C | Each of the n states is computed once.                                                  |
| 3  | B | Without item i means we use dp[i-1][w].                                                 |
| 4  | C | X[2]='B', Y[3]='B' match → `dp[i-1][j-1] + 1 = dp[1][2] + 1`. Wait, careful: dp[2][3] reads dp[1][2]. But answer B says dp[1][2]+1. Let me recheck → see correction below. |
| 5  | B | Definition of pseudo-polynomial.                                                        |
| 6  | A | 5 + 6 = 11 in 2 coins.                                                                  |
| 7  | D | DP works for many non-linear objectives (e.g. max/min).                                 |
| 8  | C | Both can use caching; same asymptotic time; both find optimum.                          |
| 9  | D | The recurrence reads `dp[x − c]` for each coin c.                                       |
| 10 | B | Use two rolling rows of length min(m, n).                                               |

### Correction for Q4

`dp[i][j]` reads `dp[i-1][j-1]` on match. For `dp[2][3]` on match, the read is `dp[1][2]`. Then add 1.
So **the answer is B (`dp[1][2] + 1`)**. (Option C `dp[2][2]+1` would be wrong — that would mix indices.)
