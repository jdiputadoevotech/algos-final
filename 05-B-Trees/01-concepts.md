# 05 — B / B* / B+ Trees: Concepts

## Why B-trees exist

When data lives on a **disk** (or a slow tier of memory), the bottleneck is the number of **I/O operations**, not CPU comparisons. A binary search tree with `n` keys needs `log₂ n` disk reads in the worst case. With `n = 10⁹` that's ~30 disk seeks.

A **B-tree** keeps many keys per node (typically hundreds or thousands), so its height base is `m` instead of 2. With branching factor 1000, `log_{1000}(10⁹) ≈ 3` — three disk seeks.

## B-tree definition (CLRS-style, order = t, "minimum degree")

A B-tree of **minimum degree `t ≥ 2`** satisfies:

1. Every node stores **between `t−1` and `2t−1`** keys (root is allowed `≥ 1`).
2. A node with `k` keys has **exactly `k+1` children**.
3. All **leaves are at the same depth**.
4. Keys within a node are stored **sorted**.
5. The keys partition the children: child `i` holds keys in the range `(key[i−1], key[i])`.

> Some textbooks use "order m" where a node has between ⌈m/2⌉ and m children. The CLRS variant (minimum degree t) is mathematically cleaner: max children = 2t.

## Operations

### Search

Linear (or binary) search inside a node to find the smallest key `≥ k`. If equal, found. Otherwise descend into the corresponding child.

### Insert (top-down split)

1. Walk from root toward the leaf.
2. **Before** descending into a child that is **full** (has `2t−1` keys), **split** it:
   - Promote its median key to the parent.
   - The remaining `t−1` keys go left, the other `t−1` go right.
3. Insert the new key into the leaf (always a leaf — we never insert in the middle).

Splitting top-down guarantees we never recurse back up because the parent always has room.

### Delete (down-and-fix)

When deleting from an internal node:
1. **Three cases** depending on whether the key is in a leaf, in an internal node, or must be descended into.
2. Before descending into a child with only `t−1` keys (minimum), **rebalance**:
   - Borrow a key from a sibling if the sibling has `≥ t` keys.
   - Otherwise **merge** with a sibling and pull a parent key down.

## B+ tree

Variation optimized for range queries:

- **All data lives in the leaves**. Internal nodes contain only **routing keys** (no associated values).
- **Leaves are linked** in a doubly-linked list — once you find the start of a range, you walk leaf pointers.
- Internal nodes can fan out even wider since they don't carry values.

Used by virtually every disk-backed database (MySQL InnoDB, PostgreSQL, SQLite, etc.) and filesystems (NTFS, ReiserFS, HFS+).

## B* tree

Variation that aims for higher node utilization:

- Nodes are kept **at least 2/3 full** (vs. 1/2 in B-trees).
- On insert overflow: try to **redistribute** with a sibling first; only split if the sibling is also full.
- A split produces **two nodes from three siblings** (instead of two-from-one), each ~2/3 full.

Result: shallower trees, fewer splits, but more complex insert logic.

## Variant comparison

| Variant | Min fill | Data in internal nodes | Leaf links | Use case               |
| ------- | -------- | ---------------------- | ---------- | ---------------------- |
| B-tree  | 1/2      | Yes                    | No         | General disk index     |
| B+ tree | 1/2      | No (routing only)      | **Yes**    | Database / FS indexes  |
| B* tree | **2/3**  | Yes                    | No         | Maximize disk utilization |

## Key exam terms

- **Order**: definition varies — either `m` (max children) or `t` (min degree). Read the question carefully.
- **Fan-out**: number of children of a node (= keys + 1).
- **Underflow**: node has fewer than the minimum keys.
- **Overflow**: node has more than the maximum keys.
- **Promote**: move a key up to the parent on a split.
- **Redistribute / Borrow**: move a key from a sibling through the parent.
- **Merge**: combine two adjacent siblings and pull a parent key down.
