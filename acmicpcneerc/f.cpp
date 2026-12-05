#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const long long INF = 1000000000000000000;

struct Road {
    int u, v, l;
};

struct GraphEdge {
    int to;
    int weight;
};

vector<long long> dijkstra(int start, int n, const vector<vector<GraphEdge>>& adj) {
    vector<long long> dist(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    
    dist[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        
        if (d > dist[u]) continue;
        
        for (const auto& edge : adj[u]) {
            if (dist[u] + edge.weight < dist[edge.to]) {
                dist[edge.to] = dist[u] + edge.weight;
                pq.push({dist[edge.to], edge.to});
            }
        }
    }
    return dist;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    
    int n, x, y;
    cin >> n >> x >> y;
    
    int m;
    cin >> m;
    
    vector<vector<GraphEdge>> adj(n + 1);
    vector<Road> roads(m);
    for (int i = 0; i < m; ++i) {
        cin >> roads[i].u >> roads[i].v >> roads[i].l;
        adj[roads[i].u].push_back({roads[i].v, roads[i].l});
        adj[roads[i].v].push_back({roads[i].u, roads[i].l});
    }
    
    vector<long long> distX = dijkstra(x, n, adj);
    vector<long long> distY = dijkstra(y, n, adj);
    
    long long shortest_dist = distX[y];
    
    // пути между X и Y вообще не существует
    if (shortest_dist >= INF) {
        for (int i = 1; i <= n; ++i) {
            cout << 0 << (i == n ? "" : " ");
        }
        cout << "\n";
        return 0;
    }
    
    // вершины, которые лежат хотя бы на одном кратчайшем пути
    vector<bool> in_gspd(n + 1, false);
    for (int i = 1; i <= n; ++i) {
        if (distX[i] + distY[i] == shortest_dist) {
            in_gspd[i] = true;
        }
    }
    
    // cобираем временные метки когда преступник может быть на перекрёстках
    vector<long long> T;
    for (int i = 1; i <= n; ++i) {
        if (in_gspd[i]) {
            T.push_back(distX[i]);
        }
    }
    sort(T.begin(), T.end());
    T.erase(unique(T.begin(), T.end()), T.end());
    
    int p = T.size();
    vector<int> vertex_count(p, 0);
    for (int i = 1; i <= n; ++i) {
        if (in_gspd[i]) {
            int idx = lower_bound(T.begin(), T.end(), distX[i]) - T.begin();
            vertex_count[idx]++;
        }
    }
    
    vector<int> diff(p + 1, 0);
    for (int i = 0; i < m; ++i) {
        int u = roads[i].u;
        int v = roads[i].v;
        int l = roads[i].l;
        
        // направление u -> v
        if (in_gspd[u] && in_gspd[v] && distX[u] + l == distX[v]) {
            long long L = distX[u];
            long long R = distX[v];
            int idx1 = upper_bound(T.begin(), T.end(), L) - T.begin();
            int idx2 = lower_bound(T.begin(), T.end(), R) - T.begin() - 1;
            if (idx1 <= idx2) {
                diff[idx1]++;
                diff[idx2 + 1]--;
            }
        }
        // направление v -> u
        if (in_gspd[v] && in_gspd[u] && distX[v] + l == distX[u]) {
            long long L = distX[v];
            long long R = distX[u];
            int idx1 = upper_bound(T.begin(), T.end(), L) - T.begin();
            int idx2 = lower_bound(T.begin(), T.end(), R) - T.begin() - 1;
            if (idx1 <= idx2) {
                diff[idx1]++;
                diff[idx2 + 1]--;
            }
        }
    }

    // префиксные суммы для получения итогового количества дорог
    vector<int> edge_count(p, 0);
    int curr = 0;
    for (int i = 0; i < p; ++i) {
        curr += diff[i];
        edge_count[i] = curr;
    }
    
    for (int i = 1; i <= n; ++i) {
        if (!in_gspd[i]) {
            cout << 0;
        } else {
            int idx = lower_bound(T.begin(), T.end(), distX[i]) - T.begin();
            cout << vertex_count[idx] + edge_count[idx];
        }
        if (i < n) cout << " ";
    }
    cout << "\n";
    
    return 0;
}