#include <iostream>
#include <vector>
#include <numeric>

struct DSU {
    std::vector<int> parent;
    std::vector<int> size;
    int max_size;

    DSU(int n) {
        parent.resize(n);
        std::iota(parent.begin(), parent.end(), 0);
        size.assign(n, 1);
        max_size = 0;
    }

    int find(int v) {
        if (v == parent[v]) return v;
        return parent[v] = find(parent[v]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (size[a] < size[b]) std::swap(a, b);
            parent[b] = a;
            size[a] += size[b];
            if (size[a] > max_size) max_size = size[a];
        }
    }
};

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);
    
    int n, m, k;
    std::cin >> n >> m >> k;

    std::vector<std::string> grid(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> grid[i];
    }

    DSU dsu(n * m);
    std::vector<std::vector<bool>> active(n, std::vector<bool>(m, false));

    // идем снизу вверх
    for (int row = n - 1; row >= 0; --row) {
        for (int col = 0; col < m; ++col) {
            if (grid[row][col] == '.') {
                active[row][col] = true;
                int current_idx = row * m + col;

                if (dsu.max_size < 1) dsu.max_size = 1;

                int deltaRow[] = {0, 0, 1};
                int deltaCol[] = {1, -1, 0};

                for (int i = 0; i < 3; ++i) {
                    int neiRow = row + deltaRow[i];
                    int neiCol = col + deltaCol[i];

                    if (neiRow >= 0 && neiRow < n && neiCol >= 0 && neiCol < m && active[neiRow][neiCol]) {
                        dsu.unite(current_idx, neiRow * m + neiCol);
                    }
                }
            }
        }
        
        if (dsu.max_size >= k) {
            std::cout << row + 1 << std::endl;
            return 0;
        }
    }

    std::cout << -1 << std::endl;
    return 0;
}