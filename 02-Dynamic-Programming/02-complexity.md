# 02 — Dynamic Programming: Complexity

A DP's complexity is **(number of states) × (work per state)**.

| Problem            | States    | Work/state | Time         | Space        | Notes                              |
| ------------------ | --------- | ---------- | ------------ | ------------ | ---------------------------------- |
| Fibonacci (memo)   | O(n)      | O(1)       | **O(n)**     | O(n)         | One state per `n`.                 |
| Fibonacci (tab)    | O(n)      | O(1)       | **O(n)**     | O(n) → **O(1)** | Keep only last two values.       |
| 0/1 Knapsack       | O(n·W)    | O(1)       | **O(n·W)**   | O(n·W) → O(W) | Roll forward over rows.            |
| LCS                | O(m·n)    | O(1)       | **O(m·n)**   | O(m·n) → O(min(m,n)) | Two rolling rows works.   |
| Coin Change (min)  | O(amount) | O(\|coins\|) | **O(amount · k)** | O(amount) | `k = number of denominations`.   |

`W = knapsack capacity`, `m, n = string lengths`, `k = number of coin types`.

## Important reminders

- **Knapsack is pseudo-polynomial.** O(n·W) is polynomial in *W as a number*, but exponential in the **number of bits** to represent W. This is why 0/1 Knapsack is NP-hard in the formal sense.
- **Memo vs Tab same big-O.** They differ in constants and which subproblems get computed, not in asymptotic time.
- **Naive recursive Fibonacci** is O(φⁿ) ≈ O(1.618ⁿ), not O(2ⁿ) exactly — but "O(2ⁿ)" is the answer you'll see on MC.
- **Space optimization** is a common follow-up: most 2D DPs only depend on the previous row → can drop to O(n) space. Worth mentioning if the exam asks.

## Recurrences at a glance

```
Fibonacci:    F(n) = F(n-1) + F(n-2)
Knapsack:     K(i, w) = max( K(i-1, w),  K(i-1, w-wᵢ) + vᵢ )
LCS:          L(i, j) = L(i-1, j-1) + 1                       if X[i] == Y[j]
                       = max( L(i-1, j), L(i, j-1) )         otherwise
Coin Change:  M(x) = 1 + min over c ≤ x of  M(x - c)
```
