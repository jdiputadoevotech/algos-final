# 03 — Skip List: Complexity

`n` = number of keys, `p` = promotion probability (default 1/2).

| Operation | Expected   | Worst (rare) | Space (expected)   |
| --------- | ---------- | ------------ | ------------------ |
| Search    | O(log n)   | O(n)         | O(n)               |
| Insert    | O(log n)   | O(n)         | O(n)               |
| Delete    | O(log n)   | O(n)         | O(n)               |
| Min       | O(1)       | O(1)         | —                  |
| Range scan of k items | O(log n + k) | O(n) | — |

## Why expected O(log n)?

- A node reaches level `i` with probability `pⁱ` (i.e. `(1/2)ⁱ`).
- Expected highest level = `log_{1/p}(n) = log₂ n`.
- At each level, the search advances past O(1/p) = O(2) nodes on average before dropping down.
- So total work = (levels) × (work per level) = O(log n) × O(1) = **O(log n)**.

## Expected space

Each key contributes `1 + p + p² + ... = 1/(1−p)` pointers on average.
With p = 1/2, that's **2 pointers per key** → **O(n)** total.

## Tunable parameters

- **p (promotion probability)**: lower p → fewer levels, less space, slower search. Higher p → more levels, more space, faster search. p = 1/2 is the sweet spot.
- **MAX_LEVEL**: should be ≥ `log_{1/p}(N_max)` for expected number of keys `N_max`. Common: `MAX_LEVEL = 16` (good for up to ~65k keys with p = 1/2).

## Comparison to balanced trees

| Property           | Skip List           | AVL / RB Tree           |
| ------------------ | ------------------- | ----------------------- |
| Asymptotic time    | Expected O(log n)   | Worst-case O(log n)     |
| Implementation     | Simpler (no rotations) | Complex (rotations + cases) |
| Worst case         | O(n) — but rare      | Strict O(log n)         |
| Concurrent access  | Easier to make lock-free | Harder              |
| Space              | O(n) (~2 pointers/key) | O(n) (~3 pointers/key in RB) |
