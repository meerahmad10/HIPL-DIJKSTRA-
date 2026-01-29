# HIPL-Dijkstra Hybrid

**Efficient Shortest Path Computation with Caching and O(1) Lookups**

A practical hybrid algorithm that combines:

- **HIPL** (Hash-Indexed Parent Lookup) — for O(1) node indexing and fast parent-based path reconstruction  
- **Dijkstra's algorithm** — for guaranteed optimal paths in weighted graphs  
- **Per-source caching** — with LRU-style eviction for repeated queries from the same source  

Ideal for applications with frequent shortest-path queries from a limited set of sources (e.g., network routing hubs, logistics depots, social graph analysis, recommendation systems).

## Features

- Dynamic node addition with string IDs (internally mapped to integers for speed)  
- Weighted **directed** graph support  
- Early-stopping Dijkstra for single-pair shortest path (SPSP) queries  
- Bounded LRU-style cache storing full SSSP trees (distances + parents) per source  
- O(path length) path reconstruction from cache after initial computation  
- Memory-efficient: cache size is configurable and automatically evicts oldest entries  



## Installation

```bash
git clone https://github.com/meerahmad10/HIPL-DIJKSTRA-.git
cd HIPL-DIJKSTRA-
