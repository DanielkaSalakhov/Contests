#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> G[100500];
std::vector<int> levels[100500];
int depth[100500], up[100500][20];
int tin[100500], tout[100500], timer;

void dfs(int v, int dpth = 0, int pre = 0) {
    tin[v] = ++timer;
    depth[v] = dpth;
    levels[dpth].push_back(tin[v]);
    
    up[v][0] = pre;
    for (int i = 1; i < 20; i++) {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }

    for (int u : G[v]) {
        if (u != pre) dfs(u, dpth + 1, v);
    }
    tout[v] = timer;
}

int lift(int v, int r) {
    for (int i = 0; i < 20; i++) {
        if ((r >> i) & 1) v = up[v][i];
    }
    return v;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    std::vector<int> roots;
    for (int i = 1; i <= n; i++) {
        int p;
        std::cin >> p;
        if (p == 0) {
            roots.push_back(i);
        } else {
            G[p].push_back(i);
        }
    }

    for (int r : roots) {
        dfs(r);
    }

    int m;
    std::cin >> m;
    while (m--) {
        int v, p;
        std::cin >> v >> p;

        if (depth[v] < p) {
            std::cout << 0 << " ";
            continue;
        }

        int ancestor = lift(v, p);
        
        int d = depth[v];

        auto it1 = std::lower_bound(levels[d].begin(), levels[d].end(), tin[ancestor]);
        auto it2 = std::upper_bound(levels[d].begin(), levels[d].end(), tout[ancestor]);

        int count = std::distance(it1, it2);
        
        std::cout << std::max(0, count - 1) << " ";
    }

    return 0;
}