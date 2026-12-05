#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // надо брать самый длинный отрезок, от которого отходят еще отрезки
    // те максимальная длина это все крайние точки / 2
    // значит ответом будет кол-во листов + 1 / 2

    int n;
    std::cin >> n;

    std::vector<int> tree(n + 2, 0);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        std::cin >> u >> v;
        tree[u]++;
        tree[v]++;
    }

    int ends_count = 0;

    for (int i = 1; i <= n; i++) {
        if (tree[i] == 1) {
            ends_count++;
        }
    }

    std::cout << (ends_count + 2 - 1) / 2 << "\n";
}