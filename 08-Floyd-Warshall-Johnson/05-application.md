# 08 — Floyd-Warshall & Johnson's: Real-World Applications

All-pairs shortest path (APSP) — *every* node to *every* other node. Used when you need a full distance matrix rather than a single source.

## Floyd-Warshall

`O(V³)` time, `O(V²)` space, handles negative edges (no negative cycles). Wins when the graph is **dense** or small.

### Routing & Networks

- **Pre-computed routing tables** — small or stable networks (campus LANs, factory floor networks, satellite mesh networks) pre-compute the full distance matrix once and look up routes in O(1). OSPF can use it on small areas.
- **Telephone-network call routing** — historic AT&T toll-routing tables were built with Floyd-Warshall on the inter-exchange graph.
- **Mesh networks (Zigbee, Thread)** — small IoT networks (smart-home hubs, industrial sensors) often pre-compute APSP because the graph is tiny and rarely changes.

### Graph Analysis

- **Transitive closure** — Warshall's algorithm (a Floyd-Warshall variant with boolean OR/AND) tells you reachability between every pair. Used in:
  - **Database query optimization** — reachability between table joins.
  - **Compilers** — reaching-definition analysis, alias analysis.
  - **Access control** — "can user X reach resource Y through any chain of group memberships?"
- **Social network metrics** — computing graph **diameter**, **radius**, and **centrality** (betweenness, closeness) for small-to-medium networks requires APSP. Used in academic studies of Twitter, Facebook subgraphs, citation networks.
- **Small-world & Six-degrees-of-X analyses** — Erdős numbers, Bacon numbers on collaboration graphs.

### Game AI & Simulation

- **RTS games on small maps** — pre-compute distance between every pair of strategic locations so the AI can pick attack targets in O(1).
- **Traffic simulation (SUMO, MATSim)** — when the road network is small enough, APSP is cached.
- **Board games** — shortest paths in games like Risk, Settlers of Catan for AI planning.

### Bioinformatics

- **Metabolic pathway analysis** — shortest reaction chain between any two metabolites in a small organism's network.
- **Protein–protein interaction networks** — pairwise distance for similarity clustering.

## Johnson's Algorithm

`O(V² log V + VE)`. Wins when the graph is **sparse** *and* has negative edges. Combines Bellman-Ford (to reweight) with Dijkstra (run V times).

### When chosen over Floyd-Warshall

- **Large sparse road networks with toll discounts** — when you really do need all-pairs and some edges have negative weights (rebates, incentives).
- **Operations research** — supply-chain optimization on sparse logistics graphs where some legs are subsidized.
- **Academic / research code** — `networkx.all_pairs_shortest_path` in Python picks Johnson's for sparse graphs.

### Real systems that need APSP

- **Network monitoring tools** — SolarWinds, Cisco DNA Center precompute pairwise distances for what-if failure analysis.
- **Logistics & last-mile** — UPS ORION, FedEx routing platforms run APSP on regional graphs to plan multi-stop routes (which then feed a TSP solver).
- **Distance-vector network analysis tools** — `traceroute` aggregation services.

## Floyd-Warshall vs Johnson's

| Graph property                  | Pick               |
| ------------------------------- | ------------------ |
| Dense (E ≈ V²), any V           | **Floyd-Warshall** — simpler, same big-O      |
| Sparse (E ≪ V²), large V        | **Johnson's** — O(V² log V + VE) ≪ O(V³)      |
| Very small V (< ~500)           | **Floyd-Warshall** — constants are tiny       |
| Need transitive closure only    | **Warshall** (boolean variant)                |
| Negative edges, no neg cycle    | Either                                         |
| Need single-source only         | Neither — use Dijkstra / Bellman-Ford         |

## Concrete software

- **NetworkX, igraph, SNAP** — graph-analysis libraries used by data scientists at Twitter, Facebook, academia. They expose both algorithms.
- **MATLAB / Mathematica** — `graphallshortestpaths` runs Floyd-Warshall or Johnson's depending on density.
- **Cisco DNA Center, SolarWinds NPM** — network-management products that pre-compute APSP tables.
- **UPS ORION** — proprietary routing system that uses APSP as a sub-step (UPS has claimed it saves them millions of miles per year).
- **Game engines** — small-map RTS AI in Age of Empires, Civilization use precomputed APSP for strategic planning.
