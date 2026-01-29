#include <bits/stdc++.h>
#include <ctime>
using namespace std;
/*
    HIPL-Dijkstra Hybrid
- nodeMap: unordered_map<string, int> (maps node id to index)
- adj: vector<vector<pair<int,int>>> adjacency list (neighbor, weight)
- cache: optional cache that maps source index to (dist vector, parent vector)
- Dijkstra with early stop for single pair queries
*/
struct CacheEntry {
    vector<long long> dist;
    vector<int> parent;
    long long timestamp;
};

class HybridGraph {
public:
    unordered_map<string,int> nodeMap;
    vector<string> indexToId;
    vector<vector<pair<int,int>>> adj;
    unordered_map<int, CacheEntry> cache;
    int nextIndex = 0;
    int cache_limit = 5;

    int add_node(const string &id) {
        if (nodeMap.count(id)) return nodeMap[id];
        int idx = nextIndex++;
        nodeMap[id] = idx;
        indexToId.push_back(id);
        adj.emplace_back();
        return idx;
    }

    void add_edge(const string &uId, const string &vId, int w) {
        int u = add_node(uId);
        int v = add_node(vId);
        adj[u].push_back({v,w});
    }

    //Dijkstra with early stop,returns dist and parent for source s
    CacheEntry dijkstra_with_early_stop(int s, int target = -1) {
        const long long INF = (1LL<<60);
        int n = nextIndex;
        vector<long long> dist(n, INF);
        vector<int> parent(n, -1);
        dist[s] = 0;
        using pli = pair<long long,int>;
        priority_queue<pli, vector<pli>, greater<pli>> pq;
        pq.push({0,s});
        while(!pq.empty()) {
            auto [d,u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;
            if (u == target) break;
            for (auto &e: adj[u]) {
                int v = e.first; int w = e.second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
        CacheEntry ce; ce.dist = move(dist); ce.parent = move(parent); ce.timestamp = time(nullptr);
        //simple cache management
        if ((int)cache.size() >= cache_limit) {
            //find oldest timestamp
            int oldestKey = -1; long long oldest = LLONG_MAX;
            for (auto &p : cache) {
                if (p.second.timestamp < oldest) { oldest = p.second.timestamp; oldestKey = p.first; }
            }
            if (oldestKey != -1) cache.erase(oldestKey);
        }
        cache[s] = ce;
        return cache[s];
    }

    //get shortest path from sId to tId as list of node ids
    vector<string> shortest_path(const string &sId, const string &tId) {
        if (!nodeMap.count(sId) || !nodeMap.count(tId)) return {};
        int s = nodeMap[sId], t = nodeMap[tId];
        if (cache.count(s) && cache[s].dist[t] < (1LL<<59)) {
            return reconstruct_from_cache(s, t);
        }
        CacheEntry ce = dijkstra_with_early_stop(s, t);
        if (ce.dist[t] >= (1LL<<59)) return {};
        return reconstruct_from_cache(s, t);
    }

    vector<string> reconstruct_from_cache(int s, int t) {
        vector<string> path;
        int cur = t;
        while (cur != -1) {
            path.push_back(indexToId[cur]);
            if (cur == s) break;
            cur = cache[s].parent[cur];
        }
        reverse(path.begin(), path.end());
        if (path.front() != indexToId[s]) return {};
        return path;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    HybridGraph g;
    g.add_edge("A","B",2);
    g.add_edge("A","C",5);
    g.add_edge("B","C",1);
    g.add_edge("B","D",3);
    g.add_edge("C","D",2);
    g.add_edge("D","E",4);

    auto path = g.shortest_path("A","E");
    if (path.empty()) {
        cout << "No path found\n";
    } else {
        cout << "Shortest path A->E: ";
        for (auto &s: path) cout << s << " ";
        cout << "\n";
    }
    return 0;
}