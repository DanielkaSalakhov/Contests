#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

const ll INF = 1000000000000000000LL; 

struct Edge {
    int to;
    int weight;
    int id;
};

int n, m, s, t;
std::vector<Edge> adj[1005];
int tin[1005], low[1005], timer;
bool visited[1005];
std::pair<std::pair<int, int>, int> all_edges[30005];

bool dfs(int u, std::vector<int>& path) {
    visited[u] = true;
    if (u == t) return true;
    for (auto& e : adj[u]) {
        if (!visited[e.to]) {
            if (dfs(e.to, path)) {
                path.push_back(e.id);
                return true;
            }
        }
    }
    return false;
}

bool is_reachable(int start, int target, int skip1, int skip2 = -1) {
    static int q[1005];
    static bool vis[1005];
    for (int i = 1; i <= n; i++) vis[i] = false;
    
    int head = 0, tail = 0;
    q[tail++] = start;
    vis[start] = true;
    
    while (head < tail) {
        int u = q[head++];
        if (u == target) return true;
        for (auto& e : adj[u]) {
            if (e.id == skip1 || e.id == skip2 || vis[e.to]) continue;
            vis[e.to] = true;
            q[tail++] = e.to;
        }
    }
    return false;
}

ll min_cost = INF;
std::vector<int> best_result;

void find_bridges(int u, int skip_id, int p_edge_id) {
    tin[u] = low[u] = ++timer;
    for (auto& e : adj[u]) {
        if (e.id == skip_id || e.id == p_edge_id) continue;
        if (tin[e.to]) {
            low[u] = std::min(low[u], tin[e.to]);
        } else {
            find_bridges(e.to, skip_id, e.id);
            low[u] = std::min(low[u], low[e.to]);
            
            if (low[e.to] > tin[u]) {
                if (!is_reachable(s, t, skip_id, e.id)) {
                    ll current_w = (ll)all_edges[skip_id].second + e.weight;
                    if (current_w < min_cost) {
                        min_cost = current_w;
                        best_result = {skip_id, e.id};
                    }
                }
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (!(std::cin >> n >> m)) return 0;
    std::cin >> s >> t;

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        adj[u].push_back({v, w, i});
        adj[v].push_back({u, w, i});
        all_edges[i] = {{u, v}, w};
    }

    std::vector<int> path;
    if (!dfs(s, path)) {
        std::cout << "0\n0\n\n";
        return 0;
    }

    for (int e1_id : path) {
        if (!is_reachable(s, t, e1_id)) {
            if ((ll)all_edges[e1_id].second < min_cost) {
                min_cost = all_edges[e1_id].second;
                best_result = {e1_id};
            }
        }

        for (int i = 1; i <= n; i++) tin[i] = 0;
        timer = 0;

        for (int i = 1; i <= n; i++) {
            if (!tin[i]) find_bridges(i, e1_id, -1);
        }
    }

    if (min_cost >= INF) {
        std::cout << "-1\n";
    } else {
        std::cout << min_cost << "\n" << best_result.size() << "\n";
        for (int i = 0; i < (int)best_result.size(); i++) {
            std::cout << best_result[i] << (i == (int)best_result.size() - 1 ? "" : " ");
        }
        std::cout << "\n";
    }

    return 0;
}