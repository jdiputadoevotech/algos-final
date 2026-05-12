# 03 — Skip List: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** A skip list's expected search time is:

A. O(1)
B. O(log n)
C. O(n)
D. O(n log n)

---

**Q2.** A skip list's **worst-case** search time is:

A. O(1)
B. O(log n)
C. O(n)
D. O(n²)

---

**Q3.** What determines the height of a newly inserted node in a skip list?

A. The current size of the skip list.
B. The position where the node is inserted.
C. A sequence of random coin flips (typically p = 1/2).
D. The hash of the key.

---

**Q4.** *On this iteration*: you are searching for `45` in a skip list, currently at node `20` on level `2`, and `20.forward[2] = 50`. What happens next?

A. You report 45 not found.
B. You move forward to node 50.
C. You drop down to level 1 (stay at node 20).
D. You insert 45 here.

---

**Q5.** A skip list with `n` keys and promotion probability `p = 1/2` uses expected space:

A. O(1)
B. O(log n)
C. O(n)
D. O(n log n)

---

**Q6.** Compared to a balanced BST (AVL/RB), a skip list:

A. Has strictly better asymptotic complexity.
B. Is generally simpler to implement and parallelize.
C. Cannot be made to support deletion.
D. Never degrades below O(log n) time.

---

**Q7.** The `update[]` array recorded during a skip-list insert stores:

A. All keys greater than the new key.
B. The new node's forward pointers.
C. For each level i, the last node whose forward[i] pointer must be rewired.
D. The random levels assigned to existing nodes.

---

**Q8.** Suppose every coin flip in your skip list comes up "promote". What level does each node end up at?

A. 0
B. 1
C. MAX_LEVEL
D. Random

---

**Q9.** In an empty skip list (just the header), an `insert(k)` operation:

A. Always fails — must call init() first.
B. Creates a node of height 0 (level 0 only) at minimum.
C. Creates a node of height MAX_LEVEL.
D. Requires at least three keys to maintain the invariant.

---

**Q10.** Why does Redis use skip lists for sorted sets instead of red-black trees?

A. Skip lists have better asymptotic time.
B. Skip lists are simpler, easier to keep ordered for range scans, and easier to make concurrent.
C. Red-black trees cannot store strings.
D. Skip lists use less memory in all cases.

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | B | Expected logarithmic.                                                                   |
| 2  | C | Adversarial coin flips → single linked list.                                            |
| 3  | C | Independent coin flips drive the tower height.                                          |
| 4  | C | 50 ≥ 45, so don't advance; drop a level instead.                                        |
| 5  | C | Each key costs ~2 pointers on average → linear in n.                                    |
| 6  | B | Easier to implement and parallelize, but asymptotic only matches.                       |
| 7  | C | This is the standard skip-list insert technique.                                        |
| 8  | C | Promotion never stops → reaches MAX_LEVEL.                                              |
| 9  | B | Insert at least appears at level 0.                                                     |
| 10 | B | Range scans + concurrency are the practical wins.                                       |
