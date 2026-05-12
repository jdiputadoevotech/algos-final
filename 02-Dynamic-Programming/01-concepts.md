# 02 — Dynamic Programming: Concepts

## What is Dynamic Programming (DP)?

DP is a problem-solving technique for problems with:

1. **Optimal substructure** — the optimal solution to the problem can be built from optimal solutions to *subproblems*.
2. **Overlapping subproblems** — those subproblems repeat across the recursion.

When both hold, we can solve each subproblem **once**, store its result, and reuse it.

> Without overlap → use divide-and-conquer (e.g. merge sort).
> Without optimal substructure → DP won't give a correct answer.

---

## Two flavors of DP

### Top-down (Memoization)

Write the natural recursion, then add a cache.

```
function f(state):
    if state in cache: return cache[state]
    result = ... recursive calls ...
    cache[state] = result
    return result
```

- **Pros**: Easier to write — mirrors the recursion. Only computes subproblems that are needed.
- **Cons**: Recursion overhead (call stack, possible stack overflow on deep recursion).

### Bottom-up (Tabulation)

Identify the order of subproblems (smallest → largest) and fill a table iteratively.

```
table[base_case] = ...
for state in order:
    table[state] = ... combine smaller table entries ...
return table[full_problem]
```

- **Pros**: No recursion overhead; usually faster constant factor.
- **Cons**: Computes *all* subproblems even ones not strictly needed; you must figure out the right order.

---

## The four problems in this folder

### 1. Fibonacci

`F(n) = F(n-1) + F(n-2)`, base `F(0)=0, F(1)=1`. Plain recursion is O(2ⁿ); DP cuts it to O(n).

### 2. 0/1 Knapsack

Given `n` items each with weight `wᵢ` and value `vᵢ`, and a knapsack capacity `W`, choose a subset to maximize value subject to total weight ≤ W. Each item is taken **at most once** ("0/1").

DP state: `dp[i][w]` = max value using first `i` items with capacity `w`.

Recurrence:
```
dp[i][w] = max(
    dp[i-1][w],                            // skip item i
    dp[i-1][w - wᵢ] + vᵢ   if w ≥ wᵢ        // take item i
)
```

### 3. Longest Common Subsequence (LCS)

Given two strings `X[1..m]` and `Y[1..n]`, find the length of the longest sequence that appears in both as a (not necessarily contiguous) subsequence.

State: `dp[i][j]` = LCS length of `X[1..i]` and `Y[1..j]`.

Recurrence:
```
dp[i][j] =
    0                                  if i=0 or j=0
    dp[i-1][j-1] + 1                   if X[i] == Y[j]
    max(dp[i-1][j], dp[i][j-1])        otherwise
```

### 4. Coin Change (minimum coins)

Given coin denominations `c[]` (unlimited supply) and target `amount`, find the minimum number of coins to make the amount, or report it's impossible.

State: `dp[x]` = min coins to make exactly amount `x`.

Recurrence:
```
dp[0] = 0
dp[x] = min over all c[i] ≤ x of  ( dp[x - c[i]] + 1 )
        (∞ if no such combination)
```

---

## How to design a DP solution (exam tip)

1. **Define the state**: What variables fully describe a subproblem? (Often: prefix length, capacity, position.)
2. **Define the value**: What does `dp[state]` *mean*?
3. **Write the recurrence**: How does `dp[state]` relate to smaller states?
4. **Base case(s)**: What are the trivial subproblems?
5. **Order**: In what order do you fill the table so each entry's dependencies are already computed?
6. **Answer location**: Which `dp[...]` entry is the final answer?

Get these five right and the code falls out.
