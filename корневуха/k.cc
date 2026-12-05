#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

const int SQRT = 320; // ~sqrt(100000)

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, m, q;
    std::cin >> n >> m >> q;

    std::vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
    }

    std::vector<std::vector<int>> s(m + 1);
    std::vector<int> heavy_indices;
    std::vector<int> is_heavy(m + 1, -1);

    for (int i = 1; i <= m; ++i) {
        int size;
        std::cin >> size;
        s[i].resize(size);
        for (int j = 0; j < size; ++j) {
            std::cin >> s[i][j];
        }
        if (size >= SQRT) {
            is_heavy[i] = heavy_indices.size();
            heavy_indices.push_back(i);
        }
    }

    int num_heavy = heavy_indices.size();
    // intersect[i][j] - сколько элементов пересекается между тяжелым множеством i и множеством j
    std::vector<std::vector<int>> intersect(num_heavy, std::vector<int>(m + 1, 0));
    std::vector<int> temp_map(n + 1, 0);

    for (int i = 0; i < num_heavy; ++i) {
        int h_idx = heavy_indices[i];
        for (int x : s[h_idx]) temp_map[x] = 1;
        for (int j = 1; j <= m; ++j) {
            for (int x : s[j]) {
                if (temp_map[x]) intersect[i][j]++;
            }
        }
        for (int x : s[h_idx]) temp_map[x] = 0;
    }

    std::vector<long long> heavy_sum(num_heavy, 0); // суммы элементов тяжелых множеств
    // i - индекс тяжелого множества
    // heavy_sum[i] - текущая сумма элементов множества
    std::vector<long long> heavy_add(num_heavy, 0); // помечаем сколько нужно добавить к каждому элементу тяжелого множества

    for (int i = 0; i < num_heavy; ++i) {
        for (int x : s[heavy_indices[i]]) {
            heavy_sum[i] += a[x];
        }
    }

    while (q--) {
        char type;
        std::cin >> type;
        if (type == '+') {
            int k;
            long long x;
            std::cin >> k >> x;
            if (is_heavy[k] != -1) {
                // тяжелое множество
                // ленивое обновление
                heavy_add[is_heavy[k]] += x;
            } else {
                // легкое множество
                for (int pos : s[k]) {
                    a[pos] += x;
                }
                for (int i = 0; i < num_heavy; ++i) {
                    heavy_sum[i] += (long long)intersect[i][k] * x;
                }
                // могло повлиять на тяжелые множества -> goto Here
            }
        } else {
            int k;
            std::cin >> k;
            long long res = 0;
            if (is_heavy[k] != -1) {
                res = heavy_sum[is_heavy[k]];
            } else {
                for (int pos : s[k]) {
                    res += a[pos];
                }
            }
            // Here
            // добавляем влияние легких множеств на тяжелые
            for (int i = 0; i < num_heavy; ++i) {
                res += (long long)intersect[i][k] * heavy_add[i]; // count * add те количество на сколько нужно добавить
            }
            std::cout << res << "\n";
        }
    }

    return 0;
}