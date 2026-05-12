# 02 — Dynamic Programming: Worked Traces

## Trace 1 — Fibonacci tabulation, n = 6

```
dp[0] = 0
dp[1] = 1
dp[2] = dp[1] + dp[0] = 1 + 0 = 1
dp[3] = dp[2] + dp[1] = 1 + 1 = 2
dp[4] = dp[3] + dp[2] = 2 + 1 = 3
dp[5] = dp[4] + dp[3] = 3 + 2 = 5
dp[6] = dp[5] + dp[4] = 5 + 3 = 8
```

Answer: `F(6) = 8`.

---

## Trace 2 — 0/1 Knapsack, capacity W = 5

Items:

| i | weight wᵢ | value vᵢ |
| - | --------- | -------- |
| 1 | 2         | 3        |
| 2 | 3         | 4        |
| 3 | 4         | 5        |
| 4 | 5         | 6        |

`dp[i][w]` = max value using first `i` items with capacity `w`. Rows are items, columns are capacities 0..5.

```
        w=0  w=1  w=2  w=3  w=4  w=5
i=0      0    0    0    0    0    0      (no items)
i=1      0    0    3    3    3    3      (item 1: w=2, v=3)
i=2      0    0    3    4    4    7      (item 2: w=3, v=4)
i=3      0    0    3    4    5    7      (item 3: w=4, v=5)
i=4      0    0    3    4    5    7      (item 4: w=5, v=6)
```

### Example cell: `dp[2][5]`
- Skip item 2: `dp[1][5] = 3`
- Take item 2 (w₂=3, v₂=4): `dp[1][5-3] + 4 = dp[1][2] + 4 = 3 + 4 = 7`
- Max = **7** ✓

### Example cell: `dp[3][4]`
- Skip: `dp[2][4] = 4`
- Take (w₃=4, v₃=5): `dp[2][0] + 5 = 0 + 5 = 5`
- Max = **5** ✓

### Example cell: `dp[4][5]`
- Skip: `dp[3][5] = 7`
- Take (w₄=5, v₄=6): `dp[3][0] + 6 = 6`
- Max = **7** (skip wins)

**Answer: max value = dp[4][5] = 7** (items 1 + 2, weights 2+3=5, value 3+4=7).

---

## Trace 3 — LCS, X = "AGCAT", Y = "GAC"

`dp[i][j]` = LCS length of `X[1..i]` and `Y[1..j]`. (Row 0 / col 0 are zero.)

```
           j=0  G  A  C
       i=0  0   0  0  0
       A    0   0  1  1
       G    0   1  1  1
       C    0   1  1  2
       A    0   1  2  2
       T    0   1  2  2
```

### How a cell is filled, e.g. `dp[3][3]` (X[3]='C', Y[3]='C')
- Match! `dp[2][2] + 1 = 1 + 1 = 2`.

### `dp[4][2]` (X[4]='A', Y[2]='A')
- Match! `dp[3][1] + 1 = 1 + 1 = 2`.

### `dp[5][3]` (X[5]='T', Y[3]='C')
- No match. `max(dp[4][3], dp[5][2]) = max(2, 2) = 2`.

**Answer: LCS length = 2**. (One LCS: "GA" or "AC".)

---

## Trace 4 — Coin Change, coins = {1, 3, 4}, amount = 6

`dp[x]` = min coins to make `x`. Start `dp[0]=0, dp[x≥1]=∞`.

| x | candidates                                    | dp[x] |
| - | --------------------------------------------- | ----- |
| 0 | —                                             | 0     |
| 1 | dp[1−1]+1 = 0+1                               | 1     |
| 2 | dp[2−1]+1 = 1+1                               | 2     |
| 3 | dp[3−1]+1=3; dp[3−3]+1=1                      | 1     |
| 4 | dp[4−1]+1=2; dp[4−3]+1=2; dp[4−4]+1=1         | 1     |
| 5 | dp[5−1]+1=2; dp[5−3]+1=3; dp[5−4]+1=2         | 2     |
| 6 | dp[6−1]+1=3; dp[6−3]+1=2; dp[6−4]+1=3         | **2** |

**Answer: 2 coins** (e.g., 3 + 3, or 2 + 4? No — 2 isn't a coin. So 3+3.)

Greedy would pick 4 first → 4 + 1 + 1 = **3 coins**. DP beats greedy here. (Classic counter-example to greedy coin change.)

---

## How to answer *"on this iteration..."* DP questions

For tabulation:
1. State the **current cell** being filled (e.g. `dp[3][4]`).
2. List the **predecessor cells** the recurrence reads.
3. State the values being compared and which **max/min/sum** is chosen.
4. Write the **new cell value**.

For memoization:
1. State the **current recursive call** (e.g. `f(3, 4)`).
2. Say whether the cache **hit** or **miss**.
3. On miss: list which recursive subcalls are spawned and in what order.
