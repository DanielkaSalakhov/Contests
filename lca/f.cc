#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> adj[200005];
int up[200005][20];
int tin[200005], tout[200005], timer;

void dfs(int v, int p) {
    tin[v] = ++timer;
    up[v][0] = p;
    for (int i = 1; i < 20; i++) {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }
    for (int u : adj[v]) {
        if (u != p) dfs(u, v);
    }
    tout[v] = timer;
}

bool is_ancestor(int u, int v) {
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int get_lca(int u, int v) {
    if (is_ancestor(u, v)) return u;
    if (is_ancestor(v, u)) return v;
    for (int i = 20 - 1; i >= 0; i--) {
        if (!is_ancestor(up[u][i], v)) u = up[u][i];
    }
    return up[u][0];
}

int get_lca_group(const std::vector<int>& nodes) {
    int v_min = nodes[0], v_max = nodes[0];
    for (int x : nodes) {
        if (tin[x] < tin[v_min]) v_min = x;
        if (tin[x] > tin[v_max]) v_max = x;
    }
    return get_lca(v_min, v_max);
}

bool has_node_in_subtree(int v, const std::vector<int>& nodes) {
    for (int x : nodes) {
        if (is_ancestor(v, x)) return true;
    }
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "q", stdout);

    int n;
    std::cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v); adj[v].push_back(u);
    }

    timer = 0;
    dfs(1, 1);

    int q;
    std::cin >> q;
    while (q--) {
        int r_cnt, b_cnt;
        std::cin >> r_cnt >> b_cnt;
        std::vector<int> r_nodes(r_cnt), b_nodes(b_cnt);
        for (int i = 0; i < r_cnt; i++) {
            std::cin >> r_nodes[i];
        }
        for (int i = 0; i < b_cnt; i++) {
            std::cin >> b_nodes[i];
        }

        int lr = get_lca_group(r_nodes);
        int lb = get_lca_group(b_nodes);

        bool r_on_b = is_ancestor(lb, lr) && has_node_in_subtree(lr, b_nodes);
        bool b_on_r = is_ancestor(lr, lb) && has_node_in_subtree(lb, r_nodes);

        if (r_on_b || b_on_r) {
            std::cout << "NO\n";
        } else {
            std::cout << "YES\n";
        }
    }

    return 0;
}