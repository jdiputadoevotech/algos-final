# 01 — AVL & BST: Complexity

`n` = number of nodes, `h` = height of tree.

## BST

| Operation     | Best     | Average  | Worst    | Why                                                |
| ------------- | -------- | -------- | -------- | -------------------------------------------------- |
| Search        | O(1)     | O(log n) | O(n)     | Worst = degenerate stick (sorted insertion order)  |
| Insert        | O(1)     | O(log n) | O(n)     | Walk to leaf + attach                              |
| Delete        | O(1)     | O(log n) | O(n)     | Walk + at most find in-order successor             |
| In-order walk | O(n)     | O(n)     | O(n)     | Visits every node once                             |
| Min / Max     | O(1)     | O(log n) | O(n)     | Walk far-left (min) or far-right (max)             |
| Space         | O(n)     | O(n)     | O(n)     | One node per key                                   |

Recursion stack adds O(h) auxiliary space; same applies to AVL.

## AVL

| Operation     | Best     | Average  | Worst    | Why                                          |
| ------------- | -------- | -------- | -------- | -------------------------------------------- |
| Search        | O(1)     | O(log n) | O(log n) | Height is always Θ(log n) — `h ≤ 1.44 log₂(n+2)` |
| Insert        | O(log n) | O(log n) | O(log n) | Walk down + at most **2 rotations** going back up |
| Delete        | O(log n) | O(log n) | O(log n) | Walk + up to **O(log n) rotations** along the path |
| In-order walk | O(n)     | O(n)     | O(n)     |                                              |
| Space         | O(n)     | O(n)     | O(n)     | Each node stores a height/balance field      |

### Key facts to memorize

- **AVL insert** does **at most 2 rotations** (one single or one double — but never more, because one rotation restores the height of the rebalanced subtree to what it was before insert).
- **AVL delete** can rotate at every ancestor on the way up — so up to **O(log n)** rotations, though each is O(1).
- **Height bound**: AVL tree with `n` nodes has height ≤ `1.44 · log₂(n + 2) − 0.328`.

## Common exam trick

A tree where every insert/delete is followed by exactly one rotation is **not necessarily AVL** — it could be RB or other. AVL is *defined* by the balance-factor invariant, not by the rotation behavior.
