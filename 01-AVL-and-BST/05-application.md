# 05 — AVL & BST: Real-World Applications

## Binary Search Trees (BST)

- **In-memory symbol tables** — compilers and interpreters use BST-like structures to map identifiers (variable names, function names) to their metadata during parsing.
- **Expression parsing** — abstract syntax trees (ASTs) are binary trees; arithmetic expression evaluators rely on BST-style traversal (in-order = infix, pre-order = prefix).
- **Auto-complete prefix lookups** — when the input distribution is roughly random, plain BSTs power lightweight suggestion systems.
- **Game decision trees** — turn-based AI exploring move sequences uses ordered binary trees to prune branches.

## AVL Trees

- **Database indexing where reads dominate writes** — AVL's stricter balance gives shallower trees, so analytical/read-heavy databases (and older versions of SQLite's in-memory indexes) favor AVL over red-black trees.
- **Memory-mapped data stores** — geographic information systems (GIS) and CAD software use AVL trees for spatial lookups where query latency must be predictable.
- **Network routing tables** — some routers store IP-prefix tables in AVL trees so worst-case lookup time stays bounded.
- **Real-time systems** — flight control software, medical devices, and trading systems prefer AVL when the worst-case O(log n) guarantee matters more than insert/delete throughput.
- **Linux kernel** — historically used in the original `mmap` virtual memory area (VMA) tree before being replaced by red-black trees.

## Why these algorithms specifically

| Need                                       | Choose          |
| ------------------------------------------ | --------------- |
| Simple ordered structure, random input     | Plain BST       |
| Worst-case O(log n) lookup, read-heavy     | AVL             |
| In-order iteration of a dynamic key set    | Either          |
| Range queries (`keys between a and b`)     | Either, AVL faster |

## Concrete software examples

- **SQLite** — older builds used AVL for in-memory B-tree fallback nodes.
- **GNU libavl** — reusable AVL library used in academic and embedded projects.
- **Memcached internals** — some early forks used AVL for slab indexing.
- **Computational geometry** (sweep-line algorithms) — the *active edge list* is typically an AVL or red-black tree keyed by intersection x-coordinate.
