#include <iostream>
#include <vector>

struct DSU {
    std::vector<int> parent;

    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int v) {
        if (v == parent[v]) return v;
        return parent[v] = find(parent[v]);
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a != b) {
            parent[a] = b;
            return true;
        }
        return false;
    }
};

struct Interval {
    int x, y, t_start, t_end;
};

const int MAX_COLORS = 1000005;
std::vector<Interval> color_intervals[MAX_COLORS];

int main() {
    //freopen("input.txt", "r", stdin);

    int n, m, q;

    std::cin >> n >> m >> q;

    std::vector<std::vector<int>> array(n, std::vector<int>(m, 0));

    for (int i = 0; i < q; i++) {
        int x, y, c;
        std::cin >> x >> y >> c;

        
    }

    return 0;
}