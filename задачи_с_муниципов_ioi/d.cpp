#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

ll countD(ll n) {
    ll cnt = 0;

    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            cnt++;

            if (i * i != n) {
                cnt++;
            }
        }
    }

    return cnt;
}

ll solve(ll n) {
    if (n == 1)
        return 0;

    return n - countD(n);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int T;
    cin >> T;

    while (T--) {
        ll n;
        cin >> n;

        cout << solve(n) << '\n';
    }

    return 0;
}