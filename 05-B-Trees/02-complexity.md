# 05 — B / B* / B+ Trees: Complexity

`n` = number of keys, `t` = minimum degree (so max keys/node = `2t − 1`, max children = `2t = m`).

## Time

| Operation | Disk I/O (best) | Disk I/O (worst) | CPU (worst)            | Notes                            |
| --------- | --------------- | ---------------- | ---------------------- | -------------------------------- |
| Search    | O(log_t n)      | O(log_t n)       | O(t · log_t n)         | Linear scan inside each node     |
| Insert    | O(log_t n)      | O(log_t n)       | O(t · log_t n)         | + O(t) work to split if needed   |
| Delete    | O(log_t n)      | O(log_t n)       | O(t · log_t n)         | + O(t) work to merge/borrow      |
| Range scan of k items | O(log_t n + k/B) | same | — | Especially fast in B+ tree (leaf list) |

Using binary search inside each node tightens CPU to `O(log₂(t) · log_t n) = O(log n)`. The point is: number of **node accesses** is `O(log_t n)` — flat tree.

## Height

A B-tree of minimum degree `t` with `n` keys has height:

```
h ≤ log_t( (n + 1) / 2 )
```

So with `t = 1000` and `n = 10⁹`: `h ≤ log_{1000}(5·10⁸) ≈ 3`. **Three disk reads to find any key.**

## Space

`O(n)` total: each key is stored exactly once (in a B-tree). Pointer overhead is similar to a binary tree but spread across fewer nodes.

## Variant trade-offs

| Variant | Internal nodes carry | Min fill | Splits / merges    | Range scans         |
| ------- | -------------------- | -------- | ------------------ | ------------------- |
| B-tree  | keys + values        | 1/2      | Standard           | Slower (in-order walk) |
| B+ tree | keys only (routing)  | 1/2      | Same as B-tree     | **Fast** (leaf list) |
| B*-tree | keys + values        | **2/3**  | Delayed via sibling redistribution | Standard |

For all three: search, insert, delete are **O(log_t n)** in I/O.

## When B-trees beat balanced BSTs

| Setting             | Binary BST  | B-tree (t = 1000) |
| ------------------- | ----------- | ----------------- |
| Disk seeks for 10⁹ keys | ~30      | ~3                |
| Cache locality      | Poor (one key per cache line) | Excellent (~thousands of keys per page) |
| Node size           | ~32 B       | ~4–16 KB (a page) |

In RAM with `n` small enough that everything fits in cache, a binary tree is fine. On disk or for very large in-memory sets, fan-out matters.
