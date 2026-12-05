#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

struct DSU {
    int anc[2005];
    int rank[2005];

    void init(int size) {
        for (int i = 0; i < size; i++) {
            anc[i] = i;
            rank[i] = 0;
        }
    }

    int get_leader(int v) {
        return anc[v] = (anc[v] == v ? v : get_leader(anc[v]));
    }

    bool unite(int v, int u) {
        u = get_leader(u);
        v = get_leader(v);
        if (u == v) return false;
        if (rank[u] < rank[v]) std::swap(u, v);
        anc[v] = u;
        if (rank[u] == rank[v]) rank[u]++;
        return true;
    }
};

struct Edge {
    int u, v, w;
};

int dist_matrix[2005][2005];
std::vector<std::pair<int, int>> adj[2005];

bool compare(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

bool dfs(int v, int p, ll d, int start) {
    if (d != dist_matrix[start][v]) return false;

    for (auto& edge : adj[v]) {
        int u = edge.first;
        int w = edge.second;
        if (u == p) continue;
        if (!dfs(u, v, d + w, start)) return false;
    }
    return true;
}

// дерево существует если совпадает с миностовом

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    DSU dsu;
    dsu.init(n);

    std::vector<Edge> edges;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> dist_matrix[i][j];
            if (i == j && dist_matrix[i][j] != 0) {
                std::cout << "NO\n";
                return 0;
            }
            if (i < j) {
                if (dist_matrix[i][j] == 0) {
                    std::cout << "NO\n";
                    return 0;
                }

                edges.push_back({i, j, dist_matrix[i][j]});
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (dist_matrix[i][j] != dist_matrix[j][i]) {
                std::cout << "NO\n";
                return 0;
            }
        }
    }

    if (n == 1) {
        std::string ans = "";
        if (dist_matrix[0][0] == 0) {
            ans = "YES\n";
        } else {
            ans = "NO\n";
        }
        std::cout << ans;
        return 0;
    }

    sort(edges.begin(), edges.end(), compare);

    int edges_count = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            adj[edge.u].push_back({edge.v, edge.w});
            adj[edge.v].push_back({edge.u, edge.w});
            edges_count++;
        }
    }

    if (edges_count != n - 1) {
        std::cout << "NO\n";
        return 0;
    }

    for (int i = 0; i < n; i++) {
        if (!dfs(i, -1, 0, i)) {
            std::cout << "NO\n";
            return 0;
        }
    }
    
    std::cout << "YES\n";

    return 0;
}