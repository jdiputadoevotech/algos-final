# 04 — Red-Black Trees: Complexity

`n` = number of nodes.

| Operation | Time     | Space | Rotations | Notes                                            |
| --------- | -------- | ----- | --------- | ------------------------------------------------ |
| Search    | O(log n) | O(n)  | 0         | Plain BST search; height ≤ 2·log₂(n+1).         |
| Insert    | O(log n) | O(n)  | **≤ 2**   | Plus O(log n) recolorings during fix-up walk-up. |
| Delete    | O(log n) | O(n)  | **≤ 3**   | Plus O(log n) recolorings.                       |
| Min / Max | O(log n) | O(n)  | 0         |                                                  |
| In-order  | O(n)     | O(n)  | 0         | Visits every node once.                          |

## Height bound

For a red-black tree with `n` internal nodes:

```
h ≤ 2 · log₂(n + 1)
```

Sketch of proof:
- Black-height `bh(root)` satisfies `n ≥ 2^bh − 1` (because the subtree rooted at any node `x` with `bh(x) = b` contains at least `2^b − 1` internal nodes).
- So `bh(root) ≤ log₂(n + 1)`.
- By property 4, longest path ≤ `2 · bh`.
- Therefore `h ≤ 2 · log₂(n + 1)`.

## Rotations vs recoloring

- **Recoloring is O(1) local work and may propagate up the tree** (Case 1 of insert fix-up moves the focal node up by 2 levels each iteration). Worst case: O(log n) recolorings up the path.
- **Rotations are O(1) and at most 2 per insert / 3 per delete** in total.

This means: although the *count* of recolorings can be logarithmic, the count of rotations is *constant*. That's the famous "amortized O(1) rotations" claim of RB trees and is important if rotations are expensive (e.g., in concurrent settings, each rotation requires locks).

## Comparison summary

| Property        | BST (unbalanced) | AVL          | RB           | Skip List      |
| --------------- | ---------------- | ------------ | ------------ | -------------- |
| Search worst    | O(n)             | O(log n)     | O(log n)     | O(n) (rare)    |
| Search expected | O(log n)         | O(log n)     | O(log n)     | O(log n)       |
| Insert worst    | O(n)             | O(log n)     | O(log n)     | O(n) (rare)    |
| Strict balance  | No               | `|bf| ≤ 1`    | Color rules  | Random levels  |
| Extra per-node  | —                | height byte  | color bit    | tower pointers |
