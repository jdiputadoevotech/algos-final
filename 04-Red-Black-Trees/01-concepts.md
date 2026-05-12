# 04 — Red-Black Trees: Concepts

## What is a red-black tree?

A **red-black tree (RB tree)** is a self-balancing BST where each node carries one extra bit of information — its **color**: red or black. By enforcing five color invariants, the tree guarantees its height is at most `2·log₂(n + 1)`, so all operations are **worst-case O(log n)**.

## The five properties (MEMORIZE)

1. **Every node is either red or black.**
2. **The root is black.**
3. **Every leaf (NIL) is black.** (Leaves here means the external NIL sentinels.)
4. **No red node has a red child** (i.e., red nodes' children are black). Also stated: *no two consecutive reds on any path*.
5. **Black-height invariant**: every path from a node to its descendant NIL leaves contains the same number of black nodes.

Property 5 keeps the tree roughly balanced; property 4 ensures the longest path is at most twice the shortest.

## Black-height

The **black-height (bh)** of a node `x` = number of black nodes on any path from `x` (not counting `x` itself if you adopt that convention) down to a NIL leaf.

Property 5 guarantees `bh` is well-defined. The height bound `h ≤ 2·bh` follows from property 4.

## Insertion algorithm

1. Do a normal **BST insert**.
2. Color the new node **RED** (so we don't disturb the black-height immediately).
3. **Fix-up**: while the new node's parent is red, run one of three cases at each step, walking up the tree:

   Let `z` = current node (red), `p` = parent (red), `g` = grandparent, `u` = uncle.

   - **Case 1: `u` is RED.**
     Recolor `p` and `u` to BLACK and `g` to RED. Move `z` up to `g` and continue.
   - **Case 2: `u` is BLACK, and `z` is on the "inside" (e.g. `p` is left child but `z` is right child).**
     Rotate at `p` to convert to Case 3.
   - **Case 3: `u` is BLACK, and `z` is on the "outside".**
     Recolor `p` BLACK, `g` RED, then rotate at `g` (in the direction that lifts `p`). Done.

4. After the loop, color the root BLACK.

Maximum rotations per insert: **2**.

## Deletion algorithm (sketch)

1. Standard BST delete; let `y` = the node physically removed (the in-order successor if the deleted node has two children).
2. If `y` was **black**, the black-height is now off by one along some path → run a fix-up.
3. Fix-up considers four cases (mirror of the insert cases) involving the **sibling** of the "doubly-black" placeholder. Up to **3 rotations** + recolorings.

(Delete is the messier part; many courses do insert in detail and only sketch delete.)

## Insert vs AVL comparison

| Aspect             | AVL                          | Red-Black                       |
| ------------------ | ---------------------------- | ------------------------------- |
| Balance constraint | `|bf| ≤ 1` at every node     | 5 color rules; `h ≤ 2·log(n+1)` |
| Height bound       | ~`1.44 · log₂(n+2)`           | ~`2 · log₂(n+1)`                |
| Insert rotations   | ≤ 2                          | ≤ 2                             |
| Delete rotations   | up to O(log n)               | ≤ 3                             |
| Best for           | Lookup-heavy                 | Mixed (more inserts/deletes)    |

## Where RB trees are used

- C++ `std::map`, `std::set`
- Java `TreeMap`, `TreeSet`
- Linux kernel's CFS scheduler, virtual memory area trees
- Most "ordered map" library types

## Common exam gotchas

- The **root is always black**, even immediately after insertion. (Final step of fix-up.)
- **NIL leaves count as black.** Never forget property 3 when computing black-height.
- A newly inserted node is colored **RED** initially. A black initial color would break property 5 immediately.
- **Recoloring is preferred over rotation** because it's O(1) and doesn't restructure pointers. Rotations are used only when recoloring alone can't fix it (Cases 2 and 3).
