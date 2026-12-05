#include <algorithm>
#include <iostream>
#include <vector>

struct Query {
    int a, b, id;
};

bool compareQueries(const Query& x, const Query& y) { return x.b < y.b; }

long long weights[300005];
long long dp[300005];
long long answers[300005];
Query queries[300005];

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    for (int i = 1; i <= n; ++i) { // от 1 до n
        std::cin >> weights[i];
    }

    int p;
    std::cin >> p;

    for (int i = 0; i < p; i++) {
        std::cin >> queries[i].a >> queries[i].b;
        queries[i].id = i;
    }

    std::sort(queries, queries + p, compareQueries);

    int sqrt = 547;  // sqrt(300000) ~ 547
    int current_b = -1;

    for (int i = 0; i < p; i++) {
        int a = queries[i].a;
        int b = queries[i].b;
        int id = queries[i].id;

        if (b > sqrt) {
            // запрос сложный те большой шаг решаем напрямую
            long long sum = 0;
            for (long long j = a; j <= n; j += b) {
                sum += weights[j];
            }
            answers[id] = sum;
        } else {
            // запрос простой те маленький шаг считаем динамикой
            // dp[i] - сколько веса получится если начать с i-ой коровы с шагом b
            // те dp[i] - ответ на запрос (i, b)
            if (b != current_b) {
                current_b = b;
                for (int j = n; j >= 1; j--) {
                    if (j + b > n) {
                        dp[j] = weights[j];
                    } else {
                        dp[j] = weights[j] + dp[j + b];
                    }
                }
            }
            answers[id] = dp[a];
        }
    }

    for (int i = 0; i < p; i++) {
        std::cout << answers[i] << "\n";
    }

    return 0;
}