#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

typedef long long ll;

const ll INF = 1000000000000000000;

using namespace std;

ll f(ll time, ll L, ll R) {
    // передвигаем время к ближайшей разрешенной точке
    if (time < L) return L;
    if (time > R) return R;
    return time;
}

void solve() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        ll l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;

        ll s1, d1, s2, d2;
        cin >> s1 >> d1 >> s2 >> d2;

        // задача была бы куда интереснее если бы в день было больше 2х олимпиад
        // однако раз у нас только 2 олимпиады в день то имеет смысл
        // перебрать варианты и найти для них минимальный модуль разницы
        // те раньше начинаться может либо первая олимпиада, либо вторая

        // границы
        ll maxC1 = r1 - d1;
        ll maxC2 = r2 - d2;

        ll bestAns = INF;

        // 1 варик, 1я олимп начинается раньше 2й

        ll ansC1, ansC2 = -1;

        ll maxC2V1 = maxC2;
        ll minC2V1 = max(l1 + d1, l2); // 2я олимпиада идет после 1й

        if (minC2V1 <= maxC2V1) {
            ll c2 = f(s2, minC2V1, maxC2V1);

            ll minC1V1 = l1;
            ll maxC1V1 = min(maxC1, c2 - d1);

            ll c1 = f(s1, minC1V1, maxC1V1);

            ll currentAns = abs(s1 - c1) + abs(s2 - c2);
            if (currentAns < bestAns) {
                bestAns = currentAns;
                ansC1 = c1;
                ansC2 = c2;
            }
        }

        // варик 2, 2я олимп раньше 1ой

        long long minC1V2 = max(l1, l2 + d2); // 1я начинается после 2й
        long long maxC1V2 = maxC1;

        if (minC1V2 <= maxC1V2) {
            long long c1 = f(s1, minC1V2, maxC1V2);

            // 2я олимп не должна пересекать начало c1
            long long min_c2_v2 = l2;
            long long max_c2_v2 = min(maxC2, c1 - d2);

            long long c2 = f(s2, min_c2_v2, max_c2_v2);

            long long currentAns = abs(s1 - c1) + abs(s2 - c2);
            if (currentAns < bestAns) {
                bestAns = currentAns;
                ansC1 = c1;
                ansC2 = c2;
            }
        }

        if (bestAns != INF) {
            cout << ansC1 << " " << ansC2 << "\n";
        } else {
            cout << "-1 -1\n";
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    solve();
}