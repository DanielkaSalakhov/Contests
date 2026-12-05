#include <iostream>
#include <vector>
#include <algorithm>

struct Tooth {
    int id;
    int cost;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, k, p;
    std::cin >> n >> k >> p;

    std::vector<int> B(k + 1);
    for (int i = 1; i <= k; ++i) {
        std::cin >> B[i];
    }

    // list_teeth[i] будет содержать список всех зубов на i-й десне
    std::vector<std::vector<Tooth>> list_teeth(k + 1);
    for (int i = 1; i <= n; ++i) {
        int cost, gum;
        std::cin >> cost >> gum;
        list_teeth[gum].push_back({i, cost});
    }

    // cортируем зубы по возрастанию цены
    for (int i = 1; i <= k; ++i) {
        std::sort(list_teeth[i].begin(), list_teeth[i].end(), [](const Tooth& a, const Tooth& b) {
            return a.cost < b.cost;
        });
    }

    // dp[i] — макс. количество зубов за ровно i денег
    std::vector<int> dp(p + 1, -1);
    dp[0] = 0;

    // parent[g][w] — сколько зубов взяли с десны g, если вышли на бюджет w
    std::vector<std::vector<int>> parent(k + 1, std::vector<int>(p + 1, 0));

    for (int g = 1; g <= k; ++g) {
        int m = list_teeth[g].size();
        
        if (m == 0) continue;

        // предподсчет
        // cost_for_count[c] — сколько стоит вылечить ровно c зубов на этой десне
        std::vector<int> cost_for_count(m + 1, 0);
        int current_sum = 0;
        for (int c = 1; c <= m; ++c) {
            current_sum += list_teeth[g][c - 1].cost;
            cost_for_count[c] = B[g] + current_sum; // aнестезия + сумма зубов
        }

        for (int w = p; w >= 0; --w) {
            parent[g][w] = 0; 

            for (int c = 1; c <= m; ++c) {
                int cost = cost_for_count[c];

                // если текущий рассматриваемый бюджет w позволяет оплатить cost,
                // и предыдущее состояние (w - cost) было достижимо (не равно -1)
                if (w >= cost && dp[w - cost] != -1) {
                    if (dp[w - cost] + c > dp[w]) {
                        dp[w] = dp[w - cost] + c;
                        parent[g][w] = c;
                    }
                }
            }
        }
    }

    int max_teeth = 0;
    int best_w = 0;
    for (int w = 0; w <= p; ++w) {
        if (dp[w] > max_teeth) {
            max_teeth = dp[w];
            best_w = w;
        }
    }

    std::cout << max_teeth << "\n";

    std::vector<int> chosen_teeth;
    int current_w = best_w;

    for (int g = k; g >= 1; --g) {
        int taken = parent[g][current_w];

        for (int i = 0; i < taken; ++i) {
            chosen_teeth.push_back(list_teeth[g][i].id);
        }

        if (taken > 0) { // учитываем стоимость анестезии и зубов
            int cost = B[g];
            for (int i = 0; i < taken; ++i) {
                cost += list_teeth[g][i].cost;
            }
            current_w -= cost;
        }
    }

    for (int i = 0; i < max_teeth; ++i) {
        std::cout << chosen_teeth[i] << (i == max_teeth - 1 ? "" : " ");
    }
    std::cout << "\n";

    return 0;
}