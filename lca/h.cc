#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

typedef long long ll;

std::vector<std::pair<int, int>> adj[100005];
int tin[100005], tout[100005], timer;
ll dist_root[100005];
int up[100005][20];

void dfs(int v, int p, ll d) {
    tin[v] = ++timer;
    dist_root[v] = d;
    up[v][0] = p;
    for (int i = 1; i < 20; i++) up[v][i] = up[up[v][i - 1]][i - 1];

    for (auto& edge : adj[v]) {
        if (edge.first != p) {
            dfs(edge.first, v, d + edge.second);
        }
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

ll get_dist(int u, int v) {
    if (u == 0 || v == 0) {
        return 0;
    }
    return dist_root[u] + dist_root[v] - 2 * dist_root[get_lca(u, v)];
}

struct Comparator {
    bool operator()(int a, int b) const {
        return tin[a] < tin[b];
    }
};

std::set<int, Comparator> active_nodes;
ll current_sum = 0;

void update(int x, int type) {
    if (active_nodes.empty()) {
        if (type == 1) {
            active_nodes.insert(x);
        }
        return;
    }

    if (type == -1) {
        active_nodes.erase(x);
        if (active_nodes.empty()) {
            return;
        }
    }

    auto it = active_nodes.lower_bound(x);
    int prev_v, next_v;

    // ищем соседей по циклу
    if (it == active_nodes.end()) {
        next_v = *active_nodes.begin();
    } else
        next_v = *it;

    if (it == active_nodes.begin()) {
        prev_v = *active_nodes.rbegin();
    } else {
        prev_v = *prev(it);
    }

    ll diff = get_dist(prev_v, x) + get_dist(x, next_v) - get_dist(prev_v, next_v);

    if (type == 1) {
        current_sum += diff;
        active_nodes.insert(x);
    } else {
        current_sum -= diff;
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "q", stdout);

    int n;
    std::cin >> n;
    for (int i = 0; i < n - 1; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dfs(1, 1, 0);

    int q;
    std::cin >> q;
    while (q--) {
        char type;
        std::cin >> type;
        if (type == '+') {
            int x;
            std::cin >> x;
            update(x, 1);
        } else if (type == '-') {
            int x;
            std::cin >> x;
            update(x, -1);
        } else {
            std::cout << current_sum / 2 << "\n";
        }
    }

    return 0;
}