# 05 — B / B* / B+ Trees: Worked Traces

We'll use **minimum degree `t = 2`** throughout — so each node has between 1 and 3 keys (root may have 1), and between 2 and 4 children. (Equivalent: B-tree of order 4 / "2-3-4 tree".)

## Trace 1 — B-tree insert sequence: 10, 20, 5, 6, 12, 30, 7, 17

### Insert 10
```
[10]
```

### Insert 20
```
[10 20]
```

### Insert 5
```
[5 10 20]
```

### Insert 6 → root is full (3 keys = 2t−1). Split first.

Median of [5, 10, 20] is **10**. Promote 10. Left child = [5], right child = [20]. Now insert 6:
6 < 10 → go left → [5 6].

```
       [10]
       /  \
    [5 6] [20]
```

### Insert 12
12 > 10 → right child [20] → not full → insert: [12 20].

```
       [10]
       /  \
    [5 6] [12 20]
```

### Insert 30
30 > 10 → right child [12 20] → not full → insert: [12 20 30].

```
       [10]
       /    \
    [5 6]   [12 20 30]
```

### Insert 7 → would go into [5 6] (left child). 5,6 → still has room. Insert: [5 6 7].

```
       [10]
       /    \
    [5 6 7] [12 20 30]
```

### Insert 17 → 17 < ... wait, 17 > 10 → right child [12 20 30] → full (3 keys). Split first.

Median = 20. Promote 20 to parent. Left half = [12], right half = [30]. Parent becomes [10 20]:

```
       [10 20]
       /  |   \
   [5 6 7][12][30]
```

Now insert 17: 17 > 10 and 17 < 20 → middle child [12] → not full → [12 17].

```
       [10 20]
       /  |    \
   [5 6 7][12 17][30]
```

Height = 1, all leaves at the same depth ✓.

---

## Trace 2 — Search(17) in the final tree from Trace 1

```
Iter 1: At root [10 20]. 17 > 10 and 17 < 20 → descend to middle child.
Iter 2: At [12 17]. 17 == 17 → FOUND.
```

Two node-accesses → two disk seeks in a real implementation.

---

## Trace 3 — B-tree insert that triggers a cascading split

Start with a full root (3 keys, t = 2):
```
[A B C]
```

Insert D (D > C):
1. Root is full → split before descending.
   Median = B. Promote.
   ```
         [B]
        /   \
       [A]  [C]
   ```
2. Insert D: D > B → descend right [C] → still room → [C D].
   ```
         [B]
        /   \
       [A]  [C D]
   ```

Insert E (E > D): right child [C D] has room → [C D E].

Insert F: right child [C D E] full → split first. Median = D. Promote D into parent. Parent becomes [B D].
```
       [B D]
      /  |  \
    [A] [C] [E]
```

Insert F: F > D → rightmost child [E] → [E F]. Continue...

---

## Trace 4 — B+ tree vs B-tree

After inserting the same sequence (10, 20, 5, 6, 12, 30, 7, 17) into a **B+ tree** with t = 2:

Internal nodes hold **routing keys only**; data values reside in leaves. Adjacent leaves are linked.

```
                      [10 | 20]                         ← internal (routing)
                       /   |    \
          [5 6 7] ─→ [10 12 17] ─→ [20 30]              ← leaves (linked list, contain DATA)
```

Note: 10 appears both as a router and as a leaf key — that's normal in B+ trees.

Range query "all keys in [12, 25]":
1. Descend to leaf containing 12 → land in [10 12 17].
2. Output 12, 17, then follow leaf link → [20 30]: output 20.
3. 30 > 25, stop.

Just **one tree descent + a linked-list walk**. This is why B+ trees dominate database indexes.

---

## Trace 5 — B* tree split behavior (sketch, t = 2)

Suppose node `X` overflows. In a regular B-tree we'd just split X. In a B*:

1. Check left sibling: if it has room, **redistribute**: move one or more keys (via the parent separator) into the left sibling. Done, no split.
2. Else check right sibling: same.
3. Only if **both** siblings are also full, do a **2-into-3 split**: combine X with one sibling, redistribute all keys + one parent separator into **three** nodes (instead of two).

Result: each resulting node is at least 2/3 full → fewer subsequent splits.

---

## How to answer *"on this iteration..."* B-tree questions

1. State the **current node** and the keys it contains.
2. Compare the search key to each in turn; identify the **child index** to descend into.
3. If inserting, check whether the current (or to-be-descended) node is **full**; describe the split (median promoted, halves formed).
4. After the operation, state the **height** and **whether all leaves remain at the same depth** (always yes, by invariant 3).
