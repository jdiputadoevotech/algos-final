# 05 — Skip List: Real-World Applications

Skip lists give you balanced-tree performance (expected O(log n)) without rotations. That simplicity makes them attractive whenever you'd otherwise need a red-black or AVL tree, especially in concurrent settings.

## Databases & Storage Engines

- **Redis sorted sets (`ZSET`)** — the canonical real-world skip list. Every `ZADD`, `ZRANGE`, `ZRANK` in Redis (used by Twitter, GitHub, Stack Overflow, Discord, etc.) traverses a skip list. Chosen over balanced trees specifically because the code is simpler and range queries are trivially fast.
- **LevelDB & RocksDB memtables** — Google's LevelDB and Facebook's RocksDB use skip lists for the in-memory write buffer before flushing to disk SSTables. Powers Bitcoin Core, Ethereum clients, CockroachDB, TiDB.
- **Apache Cassandra** — memtable implementation uses a concurrent skip list (`ConcurrentSkipListMap` from Java).
- **HBase** — same `ConcurrentSkipListMap` for in-memory store before flush.
- **MongoDB WiredTiger** — uses skip lists for some in-memory index structures.

## Concurrent Data Structures

- **Java `ConcurrentSkipListMap` / `ConcurrentSkipListSet`** — the JDK's lock-free concurrent ordered map. Skip lists are easier to make concurrent than balanced BSTs because there is no rebalancing rotation that touches distant nodes.
- **Lucene / Elasticsearch** — posting lists for skip-ahead during boolean query intersection.

## Networking

- **In-kernel packet scheduling** — some priority-queue implementations in network stacks use skip lists for O(log n) deadline-ordered packet dispatch.

## Why skip lists over balanced trees

| Reason                              | Why skip lists win                                    |
| ----------------------------------- | ----------------------------------------------------- |
| Simpler to implement correctly      | No rotation logic, no color/balance invariants        |
| Easier to make lock-free            | Local pointer updates only, no whole-subtree rebalance |
| Range queries are trivial           | Just walk forward at level 0                          |
| Probabilistic balance is good enough | Expected O(log n) with high probability               |

The trade-off: skip lists use slightly more memory (multi-level forward pointers) and have worst-case O(n) — but the probability of that worst case is astronomically small.

## Concrete software

- **Redis** — `redis-server`, used by half the internet for caching/leaderboards.
- **LevelDB / RocksDB** — embedded in Chrome (IndexedDB), Bitcoin Core, every blockchain node.
- **Cassandra / HBase** — petabyte-scale distributed databases at Apple, Netflix, Facebook.
- **Discord** — its messaging infrastructure famously runs on Cassandra-style skip-list memtables.
