# 05 — Red-Black Trees: Real-World Applications

RB trees are the workhorse balanced BST of production software. They're slightly looser than AVL (height bound ~2 log n vs ~1.44 log n) but rebalance with fewer rotations on insert/delete, making them better when writes are common.

## Operating System Kernels

- **Linux kernel** — RB trees are *everywhere*:
  - **Completely Fair Scheduler (CFS)** — every runnable process is a node in an RB tree keyed by virtual runtime. The leftmost node is the next task to run. This is how every modern Linux machine schedules CPU.
  - **Virtual memory areas (VMAs)** — each process's mapped memory regions live in an RB tree (`mm_struct.mm_rb`).
  - **`ext3` / `ext4` directory indexing** — htree (a variant of RB) for fast filename lookup in directories.
  - **Epoll** — the kernel's high-performance I/O event interface stores file descriptors in an RB tree.
  - **High-resolution timers** — `hrtimer` queues are RB trees keyed by expiry time.
- **FreeBSD** — virtual memory and scheduler also use RB trees.
- **Windows NT kernel** — VAD (Virtual Address Descriptors) tree, used for memory management, is an AVL/RB-style balanced tree.

## Standard Libraries

- **C++ STL** — `std::map`, `std::multimap`, `std::set`, `std::multiset` are required by spec to support O(log n) operations and ordered iteration; every major implementation (libstdc++, libc++, MSVC STL) uses red-black trees.
- **Java** — `java.util.TreeMap` and `java.util.TreeSet` are red-black trees.
- **.NET** — `SortedDictionary<K,V>` and `SortedSet<T>` use red-black trees.
- **Python `sortedcontainers`** — chose B+ trees instead, but every other major language uses RB trees for ordered maps.

## Databases

- **MySQL InnoDB** — index pages are B+ trees on disk, but in-memory adaptive hash and some internal structures use RB trees.
- **PostgreSQL** — RB trees for in-memory state tracking (active snapshots, lock tables).

## Computational Geometry

- **Sweep-line algorithms** — Bentley–Ottmann (line-segment intersection), Voronoi diagram construction, and event scheduling for graphics rendering all use RB trees as the *active structure*.

## Why RB trees over alternatives

| Compared to              | RB tree wins because                                |
| ------------------------ | --------------------------------------------------- |
| AVL                      | Fewer rotations on insert/delete → faster for mixed workloads |
| Skip list                | Deterministic worst case, slightly less memory overhead |
| B-tree                   | Simpler in-memory pointer structure; B-trees win on disk |
| Plain BST                | Worst-case bounded; degenerates never happen        |

## Concrete software

- **Every Linux machine on Earth** — CFS scheduler picks the next process from an RB tree on every context switch.
- **Every C++ program using `std::map`** — Chromium, MongoDB, LLVM/Clang, MySQL.
- **Every Java program using `TreeMap`** — Spring, Elasticsearch, Hadoop ecosystem.
- **PostgreSQL** — internal data structures throughout the server.
