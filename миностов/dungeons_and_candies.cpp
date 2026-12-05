#include <iostream>
#include <vector>
#include <string>

int get_dist(int i, int j, int n, int m, int w, const std::vector<std::string>& levels) {
    int diff = 0;
    int len = n * m;
    for (int k = 0; k < len; k++) {
        if (levels[i][k] != levels[j][k]) {
            diff++;
        }
    }
    return diff * w;
}

std::vector<int> adj[1005]; // список смежности
bool visited[1005];

void dfs(int u, int p) {
    if (u != 0) {
        std::cout << u << " " << p << std::endl;
    }

    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, u);
        }
    }
}

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m, k, w;
    std::cin >> n >> m >> k >> w;

    std::vector<std::string> levels(k + 1);

    int full_cost = n * m;

    for (int i = 1; i <= k; i++) {
        std::string level = "";

        for (int row = 0; row < n; row++) {
            std::string row_str;
            std::cin >> row_str;
            level += row_str;
        }
        levels[i] = level;
    }

    // алгоритм прима

    std::vector<int> min_dist(k + 1, full_cost);
    std::vector<int> parent(k + 1, 0);
    std::vector<bool> minostov(k + 1, false);

    min_dist[0] = 0;
    long long total_weight = 0;

    for (int i = 0; i <= k; ++i) {
        int u = -1;
        
        for (int v = 0; v <= k; ++v) {
            if (!minostov[v] && (u == -1 || min_dist[v] < min_dist[u])) {
                u = v;
            }
        }

        minostov[u] = true;
        total_weight += min_dist[u];

        if (u != 0) {
            adj[parent[u]].push_back(u);
            adj[u].push_back(parent[u]);
        }

        for (int v = 1; v <= k; ++v) {
            if (!minostov[v]) {
                int d = get_dist(u, v, n, m, w, levels);
                if (u == 0) d = full_cost;

                if (d < min_dist[v]) {
                    min_dist[v] = d;
                    parent[v] = u;
                }
            }
        }
    }

    std::cout << total_weight << std::endl;
    dfs(0, -1);
}