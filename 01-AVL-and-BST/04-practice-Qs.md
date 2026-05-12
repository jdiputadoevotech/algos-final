# 01 — AVL & BST: Practice MC Questions

> Cover the answer key at the bottom before answering.

---

**Q1.** What is the **worst-case** time complexity of searching in a BST with `n` nodes?

A. O(1)
B. O(log n)
C. O(n)
D. O(n log n)

---

**Q2.** Inserting the keys `10, 20, 30, 40, 50` into an initially empty BST (no balancing) produces a tree with height:

A. 1
B. 2
C. 4
D. 5

---

**Q3.** After inserting `30, 20, 40, 10, 25` into an AVL tree, the root of the tree is:

A. 30
B. 20
C. 40
D. 25

---

**Q4.** A node in an AVL tree has balance factor `+2` after an insertion. The newly inserted key went into the **right** subtree of the **left** child of this node. Which rotation fixes the imbalance?

A. Single right rotation (LL case)
B. Single left rotation (RR case)
C. Left-right rotation (LR case)
D. Right-left rotation (RL case)

---

**Q5.** Which of the following is **NOT** preserved by a rotation in a BST/AVL?

A. The in-order traversal order
B. The BST property
C. The height of every node
D. The set of keys in the tree

---

**Q6.** What is the **maximum** number of rotations performed during a single AVL **insertion**?

A. 1 (single rotation only)
B. 2 (single or double — but only one rebalancing operation)
C. O(log n)
D. O(n)

---

**Q7.** In a BST, to delete a node with **two children**, we replace its key with:

A. Its parent's key
B. Its left child's key
C. Its in-order successor's key (smallest of right subtree)
D. The key of the leftmost node in the entire tree

---

**Q8.** *On this iteration*: while inserting `45` into the BST below, you are currently at node `50`. What happens next?

```
        50
       /  \
      30   70
     / \
    20 40
```

A. 45 is inserted as the right child of 50.
B. The traversal moves left, because 45 < 50.
C. 45 replaces the key at node 50.
D. The traversal moves right and reaches 70.

---

**Q9.** An AVL tree with `n` nodes has height `h`. Which statement about `h` is correct?

A. `h = log₂ n` exactly.
B. `h ≤ 1.44 · log₂(n + 2)` approximately.
C. `h ≤ n / 2`.
D. `h ≥ √n`.

---

**Q10.** Which traversal of a BST yields its keys in **sorted ascending** order?

A. Pre-order
B. In-order
C. Post-order
D. Level-order (BFS)

---

## Answer key

| Q  | A | Reason                                                                                  |
| -- | - | --------------------------------------------------------------------------------------- |
| 1  | C | Degenerate (stick) BST has height n−1.                                                  |
| 2  | C | Right-only stick of 5 nodes → height = 4 (root = 10).                                   |
| 3  | A | Trace gives root 30 with subtrees `{20→10, 25}` and `{40}` — already balanced.          |
| 4  | C | "Left subtree of left child" = LL; "**right** subtree of left child" = **LR** case.     |
| 5  | C | Rotations change heights of the rotated nodes. In-order, BST property, key set preserved. |
| 6  | B | At most one single or one double rotation per insert. (Delete can take up to O(log n).) |
| 7  | C | In-order successor (or in-order predecessor — both work).                               |
| 8  | B | 45 < 50, so go left to 30.                                                              |
| 9  | B | Standard AVL height bound.                                                              |
| 10 | B | Left, root, right = sorted (BST property).                                              |
