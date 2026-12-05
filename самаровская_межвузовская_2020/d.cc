#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

struct Edge {
    int to;
    char label;
};

const int INF = 1000000000;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<Edge>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        char c;
        std::cin >> u >> v >> c;
        adj[u].push_back({v, c});
        adj[v].push_back({u, c});
    }

    std::vector<int> dist(n + 1, INF);
    std::queue<int> q;

    dist[n] = 0;
    q.push(n);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (const auto& edge : adj[u]) {
            if (dist[edge.to] == INF) {
                dist[edge.to] = dist[u] + 1;
                q.push(edge.to);
            }
        }
    }
    
    int k = dist[1];
    
    std::vector<int> parents(n + 1, 0);

    std::vector<int> current_layer;
    current_layer.push_back(1);
    
    std::vector<bool> visited(n + 1, false);
    visited[1] = true;

    std::string result_string = "";

    for (int step = 0; step < k; step++) {
        char min_char = 'z' + 1;

        for (int u : current_layer) {
            for (const auto& edge : adj[u]) {
                if (dist[edge.to] == dist[u] - 1) {
                    if (edge.label < min_char) {
                        min_char = edge.label;
                    }
                }
            }
        }

        result_string += min_char;

        std::vector<int> next_layer;
        for (int u : current_layer) {
            for (const auto& edge : adj[u]) {
                if (dist[edge.to] == dist[u] - 1 && edge.label == min_char) {
                    if (!visited[edge.to]) {
                        visited[edge.to] = true;
                        parents[edge.to] = u; // запоминаем предка для восстановления пути
                        next_layer.push_back(edge.to);
                    }
                }
            }
        }
        current_layer = std::move(next_layer); // семантика перемещения тк старый вектор уже не нужен
    }

    // восстанавливаем путь
    std::vector<int> path;
    int curr = n;
    while (curr != 1) {
        path.push_back(curr);
        curr = parents[curr];
    }
    path.push_back(1);
    std::reverse(path.begin(), path.end());

    std::cout << k << "\n";
    for (int i = 0; i <= k; ++i) {
        std::cout << path[i] << (i == k ? "" : " ");
    }
    std::cout << "\n";
    std::cout << result_string << "\n";

    return 0;
}