#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>

std::vector<std::pair<int, int>> adj[400005];
int tin[400005], low[400005], timer;
bool is_bridge[400005];
std::pair<int, int> edges[400005];
std::pair<int, int> res_edges[400005];
bool used_edge[400005];
int comp[400005], comp_size[400005], comps_cnt;
std::vector<int> current_comp;

void find_bridges(int v, int p_edge = -1) {
    tin[v] = low[v] = ++timer;
    for (auto& edge : adj[v]) {
        int to = edge.first;
        int id = edge.second;
        if (id == p_edge) continue;
        if (tin[to]) {
            low[v] = std::min(low[v], tin[to]);
        } else {
            find_bridges(to, id);
            low[v] = std::min(low[v], low[to]);
            if (low[to] > tin[v]) {
                is_bridge[id] = true;
            }
        }
    }
}

void dfs(int v) {
    tin[v] = ++timer;
    for (auto& edge : adj[v]) {
        int to = edge.first;
        int id = edge.second;
        if (used_edge[id]) continue;
        used_edge[id] = true;
        
        // ориентируем ребро v -> to
        res_edges[id] = {v, to};
        
        if (!tin[to]) {
            dfs(to);
        }
    }
}

void component(int v, int c) {
    comp[v] = c;
    comp_size[c]++;
    for (auto& edge : adj[v]) {
        int to = edge.first;
        int id = edge.second;
        if (comp[to] == -1 && !is_bridge[id]) {
            component(to, c);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
        edges[i] = {u, v};
    }

    find_bridges(1);

    // Считаем размеры компонент
    for (int i = 1; i <= n; i++) comp[i] = -1;
    int max_sz = 0, best_root = 1;
    for (int i = 1; i <= n; i++) {
        if (comp[i] == -1) {
            comps_cnt++;
            component(i, comps_cnt);
            if (comp_size[comps_cnt] > max_sz) {
                max_sz = comp_size[comps_cnt];
                best_root = i; // старт из вершины с макс компонентой
            }
        }
    }

    for (int i = 1; i <= n; i++) tin[i] = 0;
    timer = 0;
    
    // ориентируем дерево так чтобы внутри компонент были циклы
    // а мосты вели к основной компоненте
    dfs(best_root);

    std::cout << max_sz << "\n";
    for (int i = 0; i < m; i++) {
        std::cout << res_edges[i].first << " " << res_edges[i].second << "\n";
    }

    return 0;
}