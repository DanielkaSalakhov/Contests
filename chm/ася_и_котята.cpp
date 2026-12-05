#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

struct DSU {
    std::vector<int> parent;
    std::vector<std::vector<int>> groups;

    DSU(int n) {
        parent.resize(n + 1);
        std::iota(parent.begin(), parent.end(), 0); // parent[i] = i

        groups.resize(n + 1);
        for (int i = 1; i <= n; ++i) {
            groups[i].push_back(i);
        }
    }

    // поиск с сжатием пути
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }

    // сливайка
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);

        if (root_i != root_j) {
            if (groups[root_i].size() < groups[root_j].size()) {
                std::swap(root_i, root_j);
            }

            groups[root_i].insert(
                groups[root_i].end(),
                std::make_move_iterator(groups[root_j].begin()),
                std::make_move_iterator(groups[root_j].end())
            );

            groups[root_j].clear();
            groups[root_j].shrink_to_fit();
            parent[root_j] = root_i;
        }
    }

    // Вывод финального результата
    void print_result() {
        int root = find(1);
        for (int kitten : groups[root]) {
            std::cout << kitten << " ";
        }
        std::cout << "\n";
    }
};

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);
    int n;
    std::cin >> n;

    DSU dsu(n);

    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        std::cin >> x >> y;
        dsu.unite(x, y);
    }

    dsu.print_result();

    return 0;
}