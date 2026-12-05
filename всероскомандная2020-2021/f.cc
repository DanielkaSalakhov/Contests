#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int to;
    int id;
};

bool visited_edges[200005];
bool visited_vertices[100005];

vector<std::vector<Edge>> adj;

int bead_colors[200005];
int bead_of_vertex[100005];

int current_bead_count = 1;

vector<pair<int, int>> tree_edges;
// заготовка - это дерево тк должна содержать m нитей и иметь 1 путь между любыми двумя вершинами
// колво бусинок = m + 1

void dfs(int u) {
    for (const auto& edge : adj[u]) {
        if (visited_edges[edge.id]) continue;

        visited_edges[edge.id] = true;

        current_bead_count += 1;

        int new_bead = current_bead_count;
        bead_colors[new_bead] = edge.to;

        tree_edges.push_back({bead_of_vertex[u], new_bead});

        if (!visited_vertices[edge.to]) {
            visited_vertices[edge.to] = true;
            bead_of_vertex[edge.to] = new_bead;
            dfs(edge.to);
        }
    }
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m;
    cin >> n >> m;

    adj.resize(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }

    bead_colors[1] = 1;
    bead_of_vertex[1] = 1;
    visited_vertices[1] = true;

    dfs(1);

    cout << current_bead_count << "\n";

    for (int i = 1; i <= current_bead_count; i++) {
        cout << bead_colors[i] << (i == current_bead_count ? "" : " ");
    }

    cout << "\n";

    for (const auto& edge : tree_edges) {
        cout << edge.first << " " << edge.second << "\n";
    }

    return 0;
}