# 05 — B-Trees: Real-World Applications

B-trees and their cousin B+ trees were *designed* for one job: minimize disk I/O when indexing data too large to fit in RAM. Every page fetched from disk costs ~10 ms (HDD) or ~100 μs (SSD), so packing many keys per node and keeping the tree shallow is the whole game.

## Database Indexes — the dominant use case

- **MySQL InnoDB** — every table is a clustered B+ tree on the primary key; every secondary index is a separate B+ tree. Used by Facebook, YouTube, Twitter, Uber, Booking.com.
- **PostgreSQL** — default index type is a B+ tree; `CREATE INDEX` with no method specified gives you a B-tree.
- **Oracle Database** — primary index structure.
- **SQL Server** — clustered and non-clustered indexes are B+ trees.
- **SQLite** — both the schema and every table/index is a B-tree on a single file. SQLite ships on every iOS device, every Android device, every modern browser (it's the world's most deployed database).
- **MongoDB** — WiredTiger storage engine uses B+ trees for indexes.

The reason it's universal: a B+ tree of order 100 holds 100³ ≈ 1 million keys in just 3 levels. A billion-row table needs only ~5 disk seeks for any lookup.

## File Systems

- **NTFS** (Windows) — the Master File Table directory index is a B+ tree.
- **HFS+ / APFS** (macOS, iOS) — catalog and extents files are B-trees.
- **ext4** (Linux) — uses HTrees (B-tree variant) for large directory indexing; extents stored in B+ trees.
- **Btrfs** (Linux) — *named after B-trees*. Everything — files, directories, snapshots, checksums — lives in copy-on-write B+ trees.
- **ZFS** (Solaris, FreeBSD, TrueNAS) — uses AVL trees in-memory and B-trees on disk.
- **ReiserFS** — variant called B*-tree.
- **XFS** (used in RHEL servers, NAS appliances) — B+ trees for free space, inode allocation, and directory indexing.

## Embedded / Specialized

- **Apple Core Data** — built on SQLite, so transitively B-trees.
- **Berkeley DB** — embedded key-value store; B-tree access method underlies countless desktop applications.
- **LMDB** (Lightning Memory-Mapped Database) — pure B+ tree, used by OpenLDAP, Monero, Bitcoin, Mozilla.
- **Cloud spanners / Spanner-likes** (Google Spanner, CockroachDB, YugabyteDB) — B+ tree-like structures sharded across machines.

## Why B-trees specifically

| Property                            | Why it matters                              |
| ----------------------------------- | ------------------------------------------- |
| High fanout (100s of keys/node)     | Few levels → few disk seeks                 |
| Nodes sized to a disk page (4–16 KB) | One I/O fetches one node                    |
| Always balanced                     | Predictable worst case                      |
| Sequential leaf links (B+ tree)     | Range scans are sequential I/O — extremely fast |
| Half-full guarantee                 | Bounded space waste                         |

## Concrete software

- **Every relational database** — MySQL, Postgres, Oracle, SQL Server, SQLite.
- **Every modern file system** — NTFS, APFS, ext4, Btrfs, ZFS, XFS.
- **LMDB** — embedded in Bitcoin, OpenLDAP, Mozilla Thunderbird's address book.
- **Lucene / Elasticsearch** — block-tree term dictionaries are B-tree inspired.
