#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

int n, m;
std::vector<int> adj[100500];
int depth[100500];
int tin[100500], low[100500], timer;
int up[100500][18];
int prefix_sum[100500];

const auto mod = 1000000007;

void dfs(int v, int p, int d) {
    tin[v] = low[v] = ++timer;
    depth[v] = d;
    up[v][0] = p;

    for (int i = 1; i < 18; i++) {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }

    for (int to : adj[v]) {
        if (to == p) continue;
        if (tin[to]) {
            // обратное ребро - нашли цикл
            low[v] = std::min(low[v], tin[to]);
        } else {
            dfs(to, v, d + 1);
            low[v] = std::min(low[v], low[to]);
        }
    }
}

void dfs_prefix(int v, int p) {
    int is_cycle_node = (low[v] < tin[v]) ? 1 : 0;
    prefix_sum[v] = prefix_sum[p] + is_cycle_node;

    for (int to : adj[v]) {
        if (to != p && up[to][0] == v) {
            dfs_prefix(to, v);
        }
    }
}

/*
void dfs(int v, int p, int d, bool mode) {
    if (mode) {
        // dfs для нахождения циклов и построения дерева
        tin[v] = low[v] = ++timer;
        depth[v] = d;
        up[v][0] = p;

        for (int i = 1; i < 18; i++) {
            up[v][i] = up[up[v][i - 1]][i - 1];
        }

        for (int to : adj[v]) {
            if (to == p) continue;
            if (tin[to]) {
                // обратное ребро
                low[v] = std::min(low[v], tin[to]);
            } else {
                dfs(to, v, d + 1, true);
                low[v] = std::min(low[v], low[to]);
            }
        }
    } else {
        // fix
        int is_cycle_node = (low[v] < tin[v]) ? 1 : 0;
        prefix_sum[v] = prefix_sum[p] + is_cycle_node;

        for (int to : adj[v]) {
            // идем только вниз
            if (to != p && up[to][0] == v) {
                dfs(to, v, 0, false);
            }
        }
    }
}
*/

int get_lca(int a, int b) {
    if (depth[a] < depth[b]) std::swap(a, b);
    for (int i = 18 - 1; i >= 0; i--) {
        if (depth[a] - (1 << i) >= depth[b]) {
            a = up[a][i];
        }
    }
    if (a == b) return a;
    for (int i = 18 - 1; i >= 0; i--) {
        if (up[a][i] != up[b][i]) {
            a = up[a][i];
            b = up[b][i];
        }
    }
    return up[a][0];
}

ll pw(ll a, ll x, ll mod_val) {
    if (x == 0) return 1 % mod_val;
    ll res = pw(a, x >> 1, mod_val);
    res = (res * res) % mod_val;
    if (x & 1) res = (res * a) % mod_val;
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    if (!(std::cin >> n >> m)) return 0;

    for (int i = 0; i < m; i++) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0, 0);

    dfs_prefix(1, 0);

    int k;
    std::cin >> k;

    while (k--) {
        int x, y;
        std::cin >> x >> y;
        int lca = get_lca(x, y);
        
        // количество циклов на пути = сумма флагов на пути от x до y
        int dist = prefix_sum[x] + prefix_sum[y] - 2 * prefix_sum[lca] + ((low[lca] < tin[lca]) ? 1 : 0);
        
        std::cout << pw(2, dist, mod) << "\n";
    }

    return 0;
}