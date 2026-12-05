#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

typedef long long ll;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;
    
    std::vector<ll> a(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
    }

    std::priority_queue<ll, std::vector<ll>, std::greater<ll>> pq;
    ll total_sum = 0;

    for (int i = 0; i < n; i++) {
        pq.push(a[i]);
        total_sum += a[i];

        // избавляемся от самых невыгодных драконов
        // если ремонт дороже собранного золота
        while (!pq.empty()) {
            ll sz = pq.size();
            ll required_cost = sz * (sz + 1) / 2;
            
            if (total_sum < required_cost) {
                total_sum -= pq.top();
                pq.pop();
            } else {
                break; 
            }
        }
    }


    // достаем дракончиков и сортируем по убыванию для порядка от самых дорогих к менее дорогим
    std::vector<ll> chosen;
    while (!pq.empty()) {
        chosen.push_back(pq.top());
        pq.pop();
    }
    std::reverse(chosen.begin(), chosen.end());

    // проходимся по битве и сохраняем максимальное достигнутое золото в течение битвы
    ll max_gold = 0;
    ll current_gold = 0;
    for (int k = 1; k <= chosen.size(); k++) {
        current_gold += (chosen[k - 1] - k);
        max_gold = std::max(max_gold, current_gold);
    }

    std::cout << max_gold << "\n";
    return 0;
}