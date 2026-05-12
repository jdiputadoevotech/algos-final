# 01 — AVL & BST: Concepts

## Binary Search Tree (BST)

A **BST** is a binary tree where, for every node `x`:

- All keys in `x.left`  are `< x.key`
- All keys in `x.right` are `> x.key`

This invariant alone gives an in-order traversal that visits keys in sorted order.

### Core operations

- **Search(k)** — start at root; if `k < node.key` go left, else right. O(h) where `h` is height.
- **Insert(k)** — walk like search; when you hit a NULL child, attach a new node there.
- **Delete(k)** — three cases:
  1. **Leaf** → just unlink it.
  2. **One child** → replace the node with its child.
  3. **Two children** → replace key with its **in-order successor** (smallest key in right subtree), then delete that successor.

### The catch

A BST's performance depends entirely on its height. Insert keys in sorted order (1, 2, 3, 4...) and you get a **degenerate "stick"** of height `n-1` — every operation becomes O(n). This is why we need balancing.

---

## AVL Tree

An **AVL tree** is a self-balancing BST where for every node:

> |height(left subtree) − height(right subtree)| ≤ 1

We call this the **balance factor (BF)**: `BF = height(left) − height(right)`. Allowed values are `-1, 0, +1`.

If an insert/delete makes some node's BF become `±2`, we **rotate** to restore balance.

### The four rotation cases

When node `Z` becomes unbalanced after an insert into subtree of its child `Y`:

| Case | Shape           | Fix                            |
| ---- | --------------- | ------------------------------ |
| LL   | Inserted into left-left of Z   | **Right rotate** at Z          |
| RR   | Inserted into right-right of Z | **Left rotate** at Z           |
| LR   | Inserted into left-right of Z  | **Left rotate** Y, then right rotate Z |
| RL   | Inserted into right-left of Z  | **Right rotate** Y, then left rotate Z |

LL and RR are "single rotations"; LR and RL are "double rotations".

### Rotations preserve the BST property

A right-rotation at `Z` (when `Y = Z.left`):

```
      Z              Y
     / \            / \
    Y   D          A   Z
   / \      →         / \
  A   B              B   D
```

In-order traversal of both: `A, Y, B, Z, D` — unchanged.

---

## BST vs AVL — when to use which

- **BST** — fine if input is known to be roughly random; simplest to implement.
- **AVL** — needed when worst-case O(log n) matters. Stricter balance than red-black, so:
  - Faster lookups (shallower tree).
  - Slower inserts/deletes (more rotations on average).
  - Good for lookup-heavy workloads.

---

## Key terms to know for MC questions

- **Height of a tree**: longest root-to-leaf path (in edges). A single node has height 0; an empty tree often defined as -1.
- **Balance factor**: `height(left) − height(right)`.
- **In-order successor**: smallest key in the right subtree (used in delete).
- **Rotation**: O(1) local restructuring that preserves BST order and adjusts height.
