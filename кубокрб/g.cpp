#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

ll solve(const vector<int>& p) {
    int l = 0;
    int r = (int)p.size() - 1;

    ll ans = 0;

    while (l <= r) {
        if (p[l] <= p[r]) {
            ans = max(ans + 1, (ll)p[l]);
            l++;
        } else {
            ans = max(ans + 1, (ll)p[r]);
            r--;
        }
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    int n, m;
    cin >> n >> m;

    vector<int> rowMax(n, 0);
    vector<int> colMax(m, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;

            rowMax[i] = max(rowMax[i], x);
            colMax[j] = max(colMax[j], x);
        }
    }

    ll ansRows = solve(rowMax);
    ll ansCols = solve(colMax);

    cout << min(ansRows, ansCols) << '\n';

    return 0;
}
