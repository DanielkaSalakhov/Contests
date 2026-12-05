#include <iostream>

struct DSU {
    int anc[105];
    int rank[105];

    void init(int size) {
        for (int i = 0; i < size; ++i) {
            anc[i] = i;
            rank[i] = 0;
        }
    }

    int get_leader(int v) {
        return anc[v] = (v == anc[v] ? v : get_leader(anc[v]));
    }

    int unite(int v, int u) {
        v = get_leader(v);
        u = get_leader(u);
        if (v == u) return 0;
        if (rank[v] < rank[u]) std::swap(v, u);
        anc[u] = v;
        if (rank[v] == rank[u]) ++rank[v];
        return 1;
    }
};

DSU dsu_colors[105];

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    for (int i = 1; i <= 100; ++i) {
        dsu_colors[i].init(n);
    }

    for (int i = 0; i < m; ++i) {
        int a, b, c;
        std::cin >> a >> b >> c;
        dsu_colors[c].unite(a, b);
    }

    int q;
    std::cin >> q;
    while (q--) {
        int u, v;
        std::cin >> u >> v;

        int count = 0;

        for (int c = 1; c <= 100; ++c) {
            if (dsu_colors[c].get_leader(u) == dsu_colors[c].get_leader(v)) {
                count++;
            }
        }

        std::cout << count << "\n";
    }

    return 0;
}