# 06 — DFS, BFS, Topological Sort: Real-World Applications

Graph traversals are foundational — they show up anywhere you model a system as nodes-and-edges.

## Breadth-First Search (BFS)

- **Shortest path in unweighted graphs** — BFS gives the minimum-edge path.
- **Social networks** — "people you may know" / *degrees of separation* on LinkedIn, Facebook, Twitter. The famous "six degrees of Kevin Bacon" is BFS over the actor-collaboration graph.
- **Web crawlers** — Googlebot, Bingbot, and the Internet Archive crawl pages level-by-level from a seed set; BFS guarantees broad coverage before going deep.
- **GPS / map services** — short-range routing (when all roads are weighted equally) and *isochrone* maps ("everywhere reachable in 15 minutes").
- **Network broadcasting** — flood-fill protocols, BitTorrent peer discovery.
- **Image processing** — flood fill (the paint-bucket tool in Photoshop/GIMP), connected component labeling.
- **Puzzle solving** — Rubik's cube solvers, sliding puzzles, chess endgame tablebases use BFS for minimum-move solutions.
- **Garbage collection** — mark-and-sweep collectors traverse the object graph from GC roots, often using BFS-style worklists.

## Depth-First Search (DFS)

- **Cycle detection** — file system loop detection, deadlock detection in OS schedulers.
- **Maze generation and solving** — most randomized maze generators use DFS.
- **Strongly connected components** — Tarjan's and Kosaraju's algorithms (both DFS-based) cluster web pages, identify cliques in social graphs.
- **Compiler analysis** — control-flow graph analysis, reaching definitions, dead-code elimination.
- **Game AI / decision trees** — minimax with alpha-beta pruning is DFS over a game tree (chess engines: Stockfish, AlphaZero's search wrapper).
- **Connectivity checks** — "are these two servers in the same network partition?"
- **Solving constraint problems** — SAT solvers, Sudoku solvers backtrack via DFS.

## Topological Sort

- **Build systems** — Make, CMake, Bazel, Gradle, Maven all topo-sort the dependency graph to decide compilation order.
- **Package managers** — `apt`, `npm`, `pip`, `cargo`, `brew` install dependencies in topological order. Detecting cycles = detecting unsatisfiable dependency loops.
- **Task scheduling** — Apache Airflow, Luigi, Prefect topo-sort DAGs of data-pipeline tasks; Kubernetes init container ordering.
- **Spreadsheet recalculation** — Excel / Google Sheets topo-sort cell dependencies so a formula evaluates after its inputs.
- **University course prerequisites** — degree-planning tools (DegreeWorks, etc.) topo-sort prerequisite chains.
- **Compilers** — instruction scheduling, link-order resolution for static libraries.
- **Project management** — Critical Path Method (CPM) in Microsoft Project, Primavera P6 begins with topological sort of task dependencies.
- **ML pipelines** — TensorFlow and PyTorch represent computation as DAGs; gradients and forward passes execute in topological order.

## Why these algorithms specifically

| Algorithm    | Best for                                   |
| ------------ | ------------------------------------------ |
| BFS          | Shortest unweighted path, level-by-level exploration, broad search |
| DFS          | Reaching deep states, cycle detection, exhaustive enumeration       |
| Topo sort    | Linearizing dependencies in a DAG          |

## Concrete software

- **Google Search** — PageRank starts with crawling the web (BFS-flavored).
- **`make` / `cmake` / `bazel`** — topo-sort on every build.
- **`npm install`** — topo-sort of `package.json` dependency tree.
- **Linux `systemd`** — service start ordering = topological sort of unit dependencies.
- **Apache Airflow** — every DAG run is a topological execution.
- **Stockfish / Lc0** — DFS over chess positions.
- **Microsoft Excel** — recalculation engine = topo sort.
