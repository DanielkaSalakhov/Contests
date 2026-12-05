#include <iostream>
#include <vector>
#include <map>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> a(n);
    std::map<int, int> total_counts;
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];

        if (a[i] <= n) {
            total_counts[a[i]]++;
        }
    }
    // отбор кандидатов
    std::vector<int> candidates;
    for (auto const& [val, count] : total_counts) {
        if (count >= val) {
            candidates.push_back(val);
        }
    }

    // pref[c][i] — сколько раз число встретилось на префиксе
    // c - индекс кандидата
    // i - позиция в массиве, те сколько раз число встретилось от начала массива до i элемента
    int num_cand = candidates.size();
    std::vector<std::vector<int>> pref(num_cand, std::vector<int>(n + 1, 0));

    for (int c = 0; c < num_cand; c++) {
        int target = candidates[c];
        for (int i = 0; i < n; i++) {
            pref[c][i + 1] = pref[c][i] + (a[i] == target ? 1 : 0);
        }
    }

    while (m--) {
        int l, r;
        std::cin >> l >> r;
        int result = 0;

        for (int c = 0; c < num_cand; c++) {
            int count_in_range = pref[c][r] - pref[c][l - 1];
            if (count_in_range == candidates[c]) { // x == count(x)
                result++;
            }
        }
        std::cout << result << "\n";
    }

    return 0;
}