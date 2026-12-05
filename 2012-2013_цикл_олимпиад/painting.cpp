#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <iomanip>

struct Component {
    long long L, R;
    long long Sum;
    int Count;

    bool operator<(const Component& other) const {
        return L < other.L;
    }
};

int main() {
    freopen("painting.in", "r", stdin);
    freopen("painting.out", "w", stdout);

    int n;
    std::cin >> n;

    std::set<Component> components;
    std::multiset<double> averages;

    for (int i = 0; i < n; ++i) {
        long long l, r, c;
        std::cin >> l >> r >> c;

        long long newL = l, newR = r;
        long long newSum = c;
        int newCount = 1;

        // поиск возможного пересечения
        auto it = components.lower_bound({l, 0, 0, 0});
        
        if (it != components.begin()) {
            auto prevIt = std::prev(it);
            if (prevIt->R > l) {
                it = prevIt;
            }
        }

        // берем и удаляем все пересекающиеся интервалы
        while (it != components.end() && it->L < r) {
            if (std::max(it->L, l) < std::min(it->R, r)) {
                newL = std::min(newL, it->L);
                newR = std::max(newR, it->R);
                newSum += it->Sum;
                newCount += it->Count;
                
                averages.erase(averages.find((double)it->Sum / it->Count));
                it = components.erase(it);
            } else {
                ++it;
            }
        }

        // новая объединенная компонента
        components.insert({newL, newR, newSum, newCount});
        averages.insert((double)newSum / newCount);

        std::cout << std::fixed << std::setprecision(6) << *averages.rbegin() << "\n";
    }

    return 0;
}