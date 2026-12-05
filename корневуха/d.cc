#include <cmath>
#include <iostream>
#include <map>
#include <vector>

typedef long long ll;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> version(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> version[i];
    }

    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int sqrt_num = std::sqrt(2 * m) + 1;

    std::vector<int> heavy_nodes;
    std::vector<int> is_heavy(n + 1, -1);

    for (int i = 1; i <= n; i++) {
        if (adj[i].size() >= sqrt_num) {
            is_heavy[i] = heavy_nodes.size();
            heavy_nodes.push_back(i);
        }
    }

    // первое значение в мапе - индекс тяжелой вершины
    // второе - версия
    // counts нужен чтобы знать сколько соседей тяжелой вершины имеют такую же
    // версию потом можно будет просто вычитать из m пары с одинаковыми версиями
    // и отвечать на запросы
    std::vector<std::map<int, int>> counts(heavy_nodes.size());
    // соседи соответственно
    std::vector<std::vector<int>> heavy_neib(n + 1);

    ll count = 0;

    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            if (u < v && version[u] == version[v]) {
                count++;
            }
            if (is_heavy[v] != -1) {
                heavy_neib[u].push_back(is_heavy[v]);
                counts[is_heavy[v]][version[u]]++;
            }
        }
    }

    int q;
    std::cin >> q;

    while (q--) {
        int c, new_v;
        std::cin >> c >> new_v;

        int old_v = version[c];

        if (old_v == new_v) {
            std::cout << m - count << "\n";
            continue;
        }

        if (is_heavy[c] != -1) {
            // если тяжелая то берем данные из кэша
            int h_index = is_heavy[c];
            count -= counts[h_index][old_v];
            count += counts[h_index][new_v];
        } else {
            // если легкая то просто перебираем
            for (int v : adj[c]) {
                if (version[v] == old_v) count--;
                if (version[v] == new_v) count++;
            }
        }
        // оповещаем соседей о смене нашей версии
        version[c] = new_v;
        for (int h_index : heavy_neib[c]) {
            counts[h_index][old_v]--;
            counts[h_index][new_v]++;
        }

        std::cout << m - count << "\n";
    }

    return 0;
}