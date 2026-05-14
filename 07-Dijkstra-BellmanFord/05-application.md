# 07 — Dijkstra & Bellman-Ford: Real-World Applications

Shortest-path on weighted graphs is one of the most directly useful algorithms in computing — it powers maps, the internet itself, and parts of finance.

## Dijkstra's Algorithm

Single-source shortest path on graphs with **non-negative** edge weights.

### GPS & Mapping

- **Google Maps, Apple Maps, Waze, OpenStreetMap routing (OSRM, Valhalla)** — the foundation of every turn-by-turn navigation app. Real systems use a heavily optimized Dijkstra variant (A*, Contraction Hierarchies, ALT) but the core is still Dijkstra.
- **Garmin, TomTom in-car GPS** — same.
- **Uber / Lyft / DoorDash dispatch** — choosing the driver with the shortest ETA to a passenger or restaurant.
- **Flight booking** — Kayak, Google Flights, Expedia run shortest-path variants over the airport-route graph, weighted by price or duration.

### Network Routing

- **OSPF (Open Shortest Path First)** — the dominant interior gateway protocol used by ISPs and large enterprises. Every OSPF router runs Dijkstra over its link-state database to build its routing table. Backbone of the modern internet.
- **IS-IS** — similar link-state protocol used by major ISPs (AT&T, Sprint, Deutsche Telekom).
- **Software-defined networks (SDN)** — OpenDaylight, ONOS controllers use Dijkstra to compute flow paths.

### Other

- **Telephone networks** — call routing through least-congested paths.
- **VLSI design** — wire routing on chips.
- **Robotics path planning** — A* (Dijkstra + heuristic) is the standard for warehouse robots (Amazon, Ocado), autonomous vacuums (Roomba), self-driving cars.
- **Video game pathfinding** — A* in StarCraft, Civilization, almost every RTS and RPG.

## Bellman-Ford Algorithm

Single-source shortest path that **handles negative edge weights** and **detects negative cycles**.

### Network Routing

- **RIP (Routing Information Protocol)** — the original interior gateway protocol, still used in small networks. Distance-vector routing is essentially distributed Bellman-Ford.
- **BGP (Border Gateway Protocol)** — the protocol that holds the *entire internet* together. BGP is a path-vector protocol, an evolved cousin of Bellman-Ford, used to exchange routing info between autonomous systems (Comcast ↔ AT&T ↔ Google, etc.).
- **EIGRP** (Cisco) — hybrid distance-vector based on Bellman-Ford principles.

### Finance — Arbitrage Detection

- **Currency arbitrage** — model exchange rates as edges with weights `−log(rate)`. A negative cycle = a sequence of trades that produces guaranteed profit. Forex trading desks and crypto arbitrage bots literally run Bellman-Ford on currency graphs.
- **Crypto exchange arbitrage** — same trick across Binance/Coinbase/Kraken order books.

### Other

- **Constraint solving** — difference constraints (`x_i − x_j ≤ c`) reduce to shortest-path; Bellman-Ford detects infeasibility via negative cycles. Used in scheduling, compilers (instruction scheduling, polyhedral loop optimization).
- **Traffic engineering** — when "cost" can be negative (e.g., incentive-based routing).

## Why one over the other

| Need                              | Use            |
| --------------------------------- | -------------- |
| All weights ≥ 0, want speed       | **Dijkstra** O((V+E) log V) |
| Negative weights possible         | **Bellman-Ford** O(VE) |
| Need to detect negative cycles    | **Bellman-Ford** |
| Distributed routing (each node knows only neighbors) | **Bellman-Ford** (RIP, BGP) |
| Single machine, full graph access | **Dijkstra**   |

## Concrete software

- **Google Maps** — billions of Dijkstra-derived route queries per day.
- **Cisco IOS / Juniper Junos** — OSPF (Dijkstra) and BGP (Bellman-Ford lineage) run on every backbone router.
- **OSRM, Valhalla, GraphHopper** — open-source routing engines used by Mapbox, Strava, Komoot.
- **Forex/crypto arbitrage bots** — Bellman-Ford negative cycle detection on rate graphs.
- **Unity & Unreal NavMesh** — A*/Dijkstra for in-game agent movement.
