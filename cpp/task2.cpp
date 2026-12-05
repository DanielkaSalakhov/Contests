#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

int main() {
    int n, K, t;
    std::cin >> n >> K >> t;

    std::vector<long long> a(n);
    std::vector<int> b(n);

    for (int i = 0; i < n; i++) {
        std::cin >> a[i] >> b[i];
        --b[i];
    }

    std::vector<std::vector<std::pair<long long, int>>> byDistrict(n);
    for (int i = 0; i < n; i++) {
        byDistrict[b[i]].push_back({a[i], i});
    }

    for (int i = 0; i < n; i++) {
        std::sort(byDistrict[i].begin(), byDistrict[i].end(),
                  [](const auto &x, const auto &y) {
                      return x.first > y.first;
                  });
    }

    std::vector<int> ptr(n, 0);

    std::priority_queue<std::pair<long long, int>> pq;
    for (int i = 0; i < n; i++) {
        if (!byDistrict[i].empty()) {
            pq.push({byDistrict[i][0].first, i});
        }
    }

    std::queue<std::pair<int, int>> cooldown;

    std::vector<int> answer(t, -1);
    long long total = 0;

    for (int day = 1; day <= t; day++) {
        while (!cooldown.empty() && cooldown.front().first == day) {
            int d = cooldown.front().second;
            cooldown.pop();
            if (ptr[d] < (int)byDistrict[d].size()) {
                pq.push({byDistrict[d][ptr[d]].first, d});
            }
        }

        if (!pq.empty()) {
            auto top = pq.top();
            pq.pop();

            long long price = top.first;
            int d = top.second;

            int idx = byDistrict[d][ptr[d]].second;
            ptr[d]++;

            total += price;
            answer[day - 1] = idx + 1;

            cooldown.push({day + K, d});
        }
    }

    std::cout << total << "\n";
    for (int i = 0; i < t; i++) {
        std::cout << answer[i] << " ";
    }
    std::cout << "\n";

    return 0;
}
