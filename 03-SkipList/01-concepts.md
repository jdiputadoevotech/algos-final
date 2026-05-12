# 03 — Skip List: Concepts

## What is a skip list?

A **skip list** is a probabilistic data structure that maintains a sorted set of keys with **expected O(log n)** search, insert, and delete — using only **linked lists**, no rotations, no balancing rules.

Picture multiple sorted linked lists stacked vertically. The bottom list contains every key. Each higher list is a "fast lane" containing roughly half the keys of the list below it. To search, you start at the top-left and skip across, dropping down only when the next key would overshoot.

```
Level 3:  H ──────────────────────────────────────── 50 ─────────
Level 2:  H ────────── 20 ──────────────── 50 ──────────── 80 ───
Level 1:  H ───── 10 ─ 20 ─ 30 ────────── 50 ─ 60 ──────── 80 ───
Level 0:  H ─ 5 ─ 10 ─ 20 ─ 30 ─ 40 ─ 45 ─ 50 ─ 60 ─ 70 ─ 80 ─ 90  (all keys)
```

`H` is the *header* (sentinel). Each node has a *tower* of forward pointers — node 20 above has 3 levels, node 30 has 1.

## Operations

### Search(k)
1. Start at the top level of the header.
2. Walk forward while `current.forward[level].key < k`.
3. When you'd overshoot, **drop down** a level.
4. Stop after dropping below level 0. The next node, if any, is the candidate; check if its key equals `k`.

### Insert(k)
1. Search for the position (record an `update[]` array — the last node *before* `k` at each level).
2. Pick a random level for the new node:
   ```
   level = 0
   while random_bit() == 1 and level < MAX_LEVEL: level++
   ```
   (Each coin flip independent, p = 1/2 by default.)
3. Splice the new node into the lists at levels 0..lvl, using `update[]`.

### Delete(k)
1. Search; record `update[]`.
2. If the candidate's key equals `k`, splice it out of every level it appears in.

## Why it works

The key insight: with random levels, the **expected** number of pointers you traverse at each level is constant (≤ 2 on average), and there are O(log n) levels expected. So total expected work is O(log n).

The **worst case** is O(n) — if the coin flips conspire to make all towers height 0, you have a plain linked list. But that's astronomically unlikely for non-trivial n.

## Invariants

1. The bottom level (level 0) contains **every** key in sorted order.
2. If a key is at level `i`, it is also at levels `0, 1, ..., i-1`.
3. Each node's forward pointer at level `i` points to the next node at level `i` (or to `NIL`).

## When to use a skip list

- **Concurrent sorted-map** workloads — easier to make lock-free than a balanced BST.
- **Simpler implementation** than red-black / AVL trees.
- Used in: Redis sorted sets, LevelDB memtables.

## Common exam terms

- **Level**: an "express lane" — higher level = fewer keys.
- **Tower**: the collection of pointers for one node across levels.
- **Header / NIL**: sentinel nodes that simplify boundary cases.
- **Promotion probability** (p): probability a node continues up a level. Usually 1/2.
- **Max level**: cap; commonly `log_{1/p}(N_max)` for expected `N_max` keys.
