#include <iostream>
#include <vector>
#include <algorithm>

const int MAX = 100005;

std::vector<int> adj[MAX];
int tin[MAX], low[MAX], timer;
bool has_bridge = false;
std::vector<std::pair<int, int>> result_edges;

void dfs(int v, int p = -1) {
    tin[v] = low[v] = ++timer;

    for (int u : adj[v]) {
        if (u == p) continue;

        if (tin[u]) {
            if (tin[u] < tin[v]) {
                result_edges.push_back({v, u});
            }
            low[v] = std::min(low[v], tin[u]);
        } else {
            result_edges.push_back({v, u});
            dfs(u, v);
            low[v] = std::min(low[v], low[u]);

            if (low[u] > tin[v]) {
                has_bridge = true;
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(1);

    if (has_bridge) {
        std::cout << 0 << std::endl;
    } else {
        for (const auto& edge : result_edges) {
            std::cout << edge.first << " " << edge.second << "\n";
        }
    }

    return 0;
}