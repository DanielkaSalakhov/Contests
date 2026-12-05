#include <algorithm>
#include <iostream>
#include <vector>
#include <string>

struct DSU {
    int anc[100500];
    int rank[100500];

    void init(int size) {
        for (int i = 0; i < size; i++) {
            anc[i] = i;
            rank[i] = 0;
        }
    }

    int get_leader(int v) {
        return anc[v] = (anc[v] == v ? v : get_leader(anc[v]));
    }

    int unite(int v, int u) {
        u = get_leader(u);
        v = get_leader(v);
        if (rank[u] < rank[v]) std::swap(u, v);
        anc[v] = u;
        if (rank[u] == rank[v]) rank[u]++;
    }
};

struct Edge {
    int u, v, w, id;
};

std::vector<std::pair<int, int>> adj[100500];
int timer;
int tin[100500];
int low[100500];
std::string result[100500];

void find_bridges(int v, int p) {
    tin[v] = low[v] = timer++;
    for (auto& edge : adj[v]) {
        int to = edge.first;
        int id = edge.second;
        if (id == p) {
            continue;
        }
        if (tin[to]) {
            low[v] = std::min(low[v], tin[to]);
        } else {
            find_bridges(to, id);
            low[v] = std::min(low[v], low[to]);
            
            if (low[to] > tin[v]) {
                result[id] = "any";
            }
        }
    }
}

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        std::cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    DSU dsu;
    dsu.init(n);

    for (int i = 0; i < m; ) {
        int j = i;
        // ищем границы группы ребер с одинаковым весом
        while (j < m && edges[j].w == edges[i].w) j++;

        // собираем все вершины, которые участвуют в ребрах этого веса
        std::vector<int> nodes;
        for (int k = i; k < j; k++) {
            int u = dsu.get_leader(edges[k].u);
            int v = dsu.get_leader(edges[k].v);
            if (u != v) {
                result[edges[k].id] = "at least one";
                adj[u].clear();
                adj[v].clear();
                tin[u] = 0;
                tin[v] = 0;
                nodes.push_back(u);
                nodes.push_back(v);
            } else {
                result[edges[k].id] = "none";
            }
        }

        // билдим временный граф
        for (int k = i; k < j; k++) {
            int u = dsu.get_leader(edges[k].u);
            int v = dsu.get_leader(edges[k].v);
            if (u != v) {
                adj[u].push_back({v, edges[k].id});
                adj[v].push_back({u, edges[k].id});
            }
        }

        // поиск мостов
        timer = 0;
        for (int v : nodes) {
            if (!tin[v]) find_bridges(v, -1);
        }

        for (int k = i; k < j; k++) {
            dsu.unite(edges[k].u, edges[k].v);
        }

        i = j;
    }

    for (int i = 0; i < m; i++) {
        std::cout << result[i] << "\n";
    }

    return 0;
}