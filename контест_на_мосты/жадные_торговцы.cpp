#include <iostream>
#include <vector>
#include <algorithm>

std::vector<int> graph[100500]; // тут только мосты
int depth[100500];
int up[100500][20];

std::vector<int> adj[100500];

int tin[100500];
int low[100500];
int timer = 0;

std::vector<std::pair<int, int>> bridges;
int component[100500]; // сопоставление номера компоненты для каждой вершины
int component_count = 0;

void find_bridges(int u, int p = -1) {
    tin[u] = low[u] = ++timer;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (tin[v]) {
            low[u] = std::min(low[u], tin[v]);
        } else {
            find_bridges(v, u);
            low[u] = std::min(low[u], low[v]);
            if (low[v] > tin[u]) {
                bridges.push_back({u, v});
            }
        }
    }
}

void find_comp(int u, int c) {
    component[u] = c;
    for (int v : adj[u]) {
        if (component[v] == -1) {
            if (low[v] > tin[u] || low[u] > tin[v]) continue;
            find_comp(v, c);
        }
    }
}

void dfs(int v, int dpth = 0, int pre = 0) {
    depth[v] = dpth;
    up[v][0] = pre;
    for (int i = 1; i < 20; i++)
        up[v][i] = up[up[v][i - 1]][i - 1];

    for (int u : graph[v])
        if (u != pre)
            dfs(u, dpth + 1, v);
}

int lift(int v, int r) {
    for (int i = 0; i < 20; i++)
        if ((r >> i) & 1)
            v = up[v][i];
    return v;
}

int get_lca(int v, int u) {
    if (depth[v] < depth[u]) std::swap(v, u);
    v = lift(v, depth[v] - depth[u]);
    if (u == v) return v;
    for (int i = 19; i >= 0; i--)
        if (up[v][i] != up[u][i]) {
            v = up[v][i];
            u = up[u][i];
        }
    return up[v][0];
}

int get_dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[get_lca(u, v)];
}

int main() {
    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    find_bridges(1);

    for (int i = 1; i <= n; i++) {
        component[i] = -1;
    }

    for (int i = 1; i <= n; i++) {
        if (component[i] == -1) {
            find_comp(i, component_count++);
        }
    }

    for (const auto& bridge : bridges) {
        int u = component[bridge.first];
        int v = component[bridge.second];
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    if (component_count > 1) {
        dfs(1, 0, 1); // запуск от корня
    }

    int k;
    std::cin >> k;

    while (k--) {
        int s, l;
        std::cin >> s >> l;

        if (component[s] == component[l]) {
            std::cout << "0\n";
        } else {
            std::cout << get_dist(component[s], component[l]) << "\n";
        }
    }

    return 0;
}