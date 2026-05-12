# 04 — Red-Black Trees: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** Which of the following is **NOT** an RB-tree property?

A. The root is black.
B. Every NIL leaf is black.
C. No red node has a red child.
D. Every node has a balance factor in {-1, 0, +1}.

---

**Q2.** Newly inserted nodes in an RB tree are colored:

A. Black, to keep the tree balanced.
B. Red, to avoid disturbing the black-height immediately.
C. Whichever color the parent is.
D. Always black, then converted to red during fix-up.

---

**Q3.** What is the worst-case height of an RB tree with `n` nodes?

A. `log₂ n`
B. `2 · log₂(n + 1)`
C. `n − 1`
D. `√n`

---

**Q4.** Maximum number of rotations performed by a single RB **insert**:

A. 1
B. 2
C. 3
D. O(log n)

---

**Q5.** Maximum number of rotations performed by a single RB **delete**:

A. 1
B. 2
C. 3
D. O(log n)

---

**Q6.** *On this iteration*: during an insert fix-up, z = newly inserted node (red), parent p (red), grandparent g, uncle u is **RED**. Which action is taken?

A. Left-rotate at g.
B. Right-rotate at p.
C. Recolor p and u to black, g to red, then move z to g.
D. Color z black and exit fix-up.

---

**Q7.** Why is the root colored black after every insert fix-up?

A. So that the BST property is preserved.
B. To enforce property 2 of RB trees; recolorings inside the loop may have flipped it red.
C. To save memory (black is the zero bit).
D. So that searches start from a "known good" state.

---

**Q8.** A red-black tree has black-height 3 (counting from root downward, not counting root). What is the **minimum** number of internal nodes possible?

A. 3
B. 7
C. 15
D. 31

---

**Q9.** Between AVL and RB trees, which generally has **faster** lookups, and which has **faster** updates?

A. AVL faster for both.
B. RB faster for both.
C. AVL faster lookups; RB faster updates.
D. AVL faster updates; RB faster lookups.

---

**Q10.** Which standard library uses red-black trees for its ordered associative containers?

A. C standard library's qsort.
B. C++ `std::map` and `std::set`.
C. Python's `dict`.
D. Rust's `Vec`.

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | D | That's the AVL invariant. RB has color properties, not balance-factor ones.             |
| 2  | B | Red insertions preserve the black-height; coloring black might violate property 5.      |
| 3  | B | Standard RB height bound.                                                               |
| 4  | B | At most 2 rotations per insert.                                                         |
| 5  | C | At most 3 rotations per delete.                                                         |
| 6  | C | Standard Case 1.                                                                        |
| 7  | B | Case 1 can recolor the grandparent (potentially the root) to red.                       |
| 8  | B | Minimum internal nodes ≥ 2^bh − 1 = 2³ − 1 = 7.                                          |
| 9  | C | AVL is more rigidly balanced → shallower → faster lookup; RB does fewer rotations on updates. |
| 10 | B | Classic example.                                                                        |
