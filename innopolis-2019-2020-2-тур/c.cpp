#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

const int SUBS = 10000;
const ll INF = -1000000000000000000;

struct Pay {
    ll c, b;
};

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int m;
    cin >> m;

    vector<Pay> payment(m);

    for (int i = 0; i < m; i++) {
        cin >> payment[i].c >> payment[i].b;
    }

    // нам выгодно брать самые прибыльные видео те те которые дадут больше подписчиков
    // сортируем по убыванию
    sort(a.rbegin(), a.rend());

    // сортируем рекламные роликик по выгоде
    sort(payment.begin(), payment.end(), [](const Pay& A, const Pay& B) {
        ll profitAB = SUBS * A.c + (SUBS - A.b) * B.c;
        ll profitBA = SUBS * B.c + (SUBS - B.b) * A.c;

        return profitAB > profitBA;
    });

    // префиксные суммы для обычных роликов
    vector<ll> prefixA(n + 1, 0);
    for (int i = 0; i < n; i++) {
        prefixA[i + 1] = prefixA[i] +  a[i];
    }

    // префиксные суммы для рекламных роликов
    vector<ll> prefixB(m + 1, 0);
    for (int i = 0; i < m; i++) {
        prefixB[i + 1] = prefixB[i] + payment[i].b;
    }

    // dp[i][j] = максимальная прибыль
    // i = количество обычных роликов
    // j = количество рекламных роликов

    vector<vector<ll>> dp(n + 1, vector<ll>(m + 1, INF));
    dp[0][0] = 0;

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            if (dp[i][j] == INF) continue;

            // 1й варик выпустить обычный ролик
            if (i < n) {
                dp[i + 1][j] = max(dp[i+1][j], dp[i][j]); 
            }

            // 2й варик выпустить рекламный
            if (j < m) {
                ll subs = SUBS + prefixA[i] - prefixB[j];
                ll profit = subs * payment[j].c;

                dp[i][j + 1] = max(dp[i][j + 1], dp[i][j] + profit); 
            }
        }
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        int d;
        cin >> d;

        ll ans = 0;

        for (int i = 0; i <= n; i++) {
            // i + j = d
            int j = d - i;
            // j = остаток который идет на рекламные ролики

            if (j >= 0 && j <= m && dp[i][j] != INF) {
                ans = max(ans, dp[i][j]);
            }
        }

        cout << ans << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    solve();
}