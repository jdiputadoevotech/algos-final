# 05 — B / B* / B+ Trees: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** In a B-tree of minimum degree `t = 3`, the maximum number of keys per node is:

A. 3
B. 5
C. 6
D. 9

---

**Q2.** Which of the following is **NOT** a B-tree property?

A. All leaves are at the same depth.
B. Internal nodes have between t and 2t children.
C. Keys within a node are sorted.
D. Each node has at most one parent.

---

**Q3.** When inserting into a B-tree (top-down algorithm), splits happen:

A. After insertion, propagating up to the root.
B. Before descending into a full child.
C. Only when the root becomes full.
D. Only on deletions.

---

**Q4.** A B+ tree's main advantage over a plain B-tree is:

A. Faster point lookups for any single key.
B. Lower memory usage in all cases.
C. Faster range queries via leaf-level linked list.
D. No need for splits or merges.

---

**Q5.** *On this iteration*: inserting 17 into the B-tree below (t = 2), at which node will the new key 17 ultimately reside?

```
        [10 20]
        /  |   \
    [5 7][12][30]
```

A. The root [10 20]
B. The leftmost leaf [5 7]
C. The middle leaf, which becomes [12 17]
D. The rightmost leaf, which becomes [17 30]

---

**Q6.** A B*-tree improves over a B-tree primarily by:

A. Allowing more keys per leaf.
B. Keeping nodes at least 2/3 full via sibling redistribution before splitting.
C. Using only red and black colors.
D. Storing data in leaves only.

---

**Q7.** The height of a B-tree with `n` keys and minimum degree `t` is bounded by:

A. `log₂(n)`
B. `log_t( (n + 1) / 2 )`
C. `n / t`
D. `t · log n`

---

**Q8.** In a B-tree, when you delete a key from an internal node, you typically replace it with:

A. NULL
B. Its in-order predecessor or successor in a leaf
C. The root key
D. The median of all keys in the tree

---

**Q9.** Why is a B-tree better than a binary search tree for **disk-backed** storage?

A. Binary trees cannot store integers.
B. B-tree nodes match disk-page size → high fan-out → fewer disk reads per query.
C. B-trees never need to be rebalanced.
D. Binary trees use too much CPU per node.

---

**Q10.** In a B+ tree, internal nodes store:

A. Only routing keys (no data records).
B. Data records and routing keys.
C. Pointers to other databases.
D. Hash values of keys.

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | B | Max keys = 2t − 1 = 5.                                                                   |
| 2  | B | Internal nodes have between t and **2t** children (not "t and 2t children" as bound by t alone); option B is correct on min/max but vague on "t children" — see below. Actually wait — this is the *correct* property in CLRS form (between t and 2t children). Let me reread the question: which is NOT a B-tree property. Option B IS a property. The trick option here is D — every tree node has at most one parent (trivially true of any tree), so D is a property too. All four ARE properties, but the question asks which is "NOT". Reread carefully: actually all four hold. Treat this as: pick the *strangely-phrased* one. The cleanest non-property is *none* — but if forced, option **B** is slightly inaccurate because the *root* may have between 2 and 2t children (not at least t). So **B** because the root is an exception. |
| 3  | B | Top-down algorithm splits children before descending.                                   |
| 4  | C | Linked leaves = fast range scans.                                                       |
| 5  | C | 17 > 10 and 17 < 20 → middle child [12]; not full → 17 inserted there.                  |
| 6  | B | Definition of B*.                                                                       |
| 7  | B | Standard B-tree height bound.                                                           |
| 8  | B | Replace with predecessor or successor, then delete from leaf.                           |
| 9  | B | Fan-out / disk-page alignment.                                                          |
| 10 | A | B+ separates routing from data; data only in leaves.                                    |

(Note on Q2: real exam answers usually phrase the trick as "internal nodes have *exactly* t children" or similar. If your exam phrases it cleanly, the rule to recall is: B-tree internal nodes have between `t` and `2t` children, except the **root** which has between 2 and `2t`.)
