#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n;
    cin >> n;

    vector<ll> inverse_rows;
    vector<ll> inverse_cols;

    for (int i = 0; i < n; ++i) {
        char type;
        ll k;
        cin >> type >> k;
        if (type == 'R') {
            inverse_rows.push_back(k);
        } else {
            inverse_cols.push_back(k);
        }
    }

    sort(inverse_rows.begin(), inverse_rows.end());
    sort(inverse_cols.begin(), inverse_cols.end());

    int m;
    cin >> m;

    while (m--) {
        ll r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;

        // количество инвертированных строк в промежутке
        ll r1_cnt = distance(
            lower_bound(inverse_rows.begin(), inverse_rows.end(), r1),
            upper_bound(inverse_rows.begin(), inverse_rows.end(), r2)
        );

        // количество инвертированных столбцов в промежутке
        ll c1_cnt = distance(
            lower_bound(inverse_cols.begin(), inverse_cols.end(), c1),
            upper_bound(inverse_cols.begin(), inverse_cols.end(), c2)
        );

        ll total_rows = r2 - r1 + 1;
        ll total_cols = c2 - c1 + 1;

        ll r0_cnt = total_rows - r1_cnt;
        ll c0_cnt = total_cols - c1_cnt;

        ll ans = r1_cnt * c0_cnt + r0_cnt * c1_cnt;
        cout << ans << "\n";
    }

    return 0;
}