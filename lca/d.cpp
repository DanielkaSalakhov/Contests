#include <iostream>
#include <vector>
#include <algorithm>

const int INF = 1000000000;

std::vector<int> adj[100005];
int depth[100005], up[100005][20];
std::vector<int> all_red_nodes;
int n, m;

void dfs(int v, int p, int d) {
    depth[v] = d;
    up[v][0] = p;
    for (int i = 1; i < 20; i++) {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }
    for (int to : adj[v]) {
        if (to != p) dfs(to, v, d + 1);
    }
}

int get_lca(int u, int v) {
    if (depth[u] < depth[v]) std::swap(u, v);
    for (int i = 19; i >= 0; i--) {
        if (depth[u] - (1 << i) >= depth[v]) u = up[u][i];
    }
    if (u == v) return u;
    for (int i = 19; i >= 0; i--) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

int get_dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[get_lca(u, v)];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    if (!(std::cin >> n >> m)) return 0;

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(1, 1, 0);
    
    all_red_nodes.push_back(1);

    for (int i = 0; i < m; i++) {
        int t, v;
        std::cin >> t >> v;

        if (t == 1) {
            all_red_nodes.push_back(v);
        } else {
            int ans = INF;

            for (int red_v : all_red_nodes) {
                ans = std::min(ans, get_dist(v, red_v));
                if (ans == 0) break; 
            }
            std::cout << ans << "\n";
        }
    }

    return 0;
}