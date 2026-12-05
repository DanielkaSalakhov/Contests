#include <iostream>
#include <vector>
#include <algorithm>

struct Edge {
    int to, id;
};

std::vector<Edge> G[100500];
int depth[100500], up[100500][20];
int diff[100500];
int edge_to_id[100500];
int ans[100500];

void dfs(int v, int dpth = 0, int pre = 1, int id = -1) {
    depth[v] = dpth;
    up[v][0] = pre;
    edge_to_id[v] = id;

    for (int i = 1; i < 20; i++)
        up[v][i] = up[up[v][i - 1]][i - 1];

    for (auto& e : G[v]) {
        if (e.to != pre)
            dfs(e.to, dpth + 1, v, e.id);
    }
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
    for (int i = 19; i >= 0; i--) {
        if (up[v][i] != up[u][i]) {
            v = up[v][i];
            u = up[u][i];
        }
    }
    return up[v][0];
}

// dfs для подсчета сумм в поддеревьях
int dfs_calc(int v, int pre = 1) {
    int total_fools = diff[v];
    for (auto& e : G[v]) {
        if (e.to != pre) {
            total_fools += dfs_calc(e.to, v);
        }
    }
    
    // если не корень, то пишем в ребро сумму из поддерева
    if (edge_to_id[v] != -1) {
        ans[edge_to_id[v]] = total_fools;
    }
    return total_fools;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        G[u].push_back({v, i});
        G[v].push_back({u, i});
    }

    dfs(1);

    int k;
    std::cin >> k;
    while (k--) {
        int u, v;
        std::cin >> u >> v;
        if (u == v) continue;
        
        int lca = get_lca(u, v);
        diff[u]++;
        diff[v]++;
        diff[lca] -= 2;
    }

    dfs_calc(1);

    for (int i = 1; i < n; i++) {
        std::cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    std::cout << "\n";

    return 0;
}