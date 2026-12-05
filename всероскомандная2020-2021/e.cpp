#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>

using namespace std;

typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    ll n;
    cin >> n;

    ll min_diff = LLONG_MAX;

    ll limit = sqrt(n);

    for (ll d = 1; d <= limit; d++) {
        if (n % d == 0) {
            ll k = n / d;
            min_diff = min(min_diff, abs(d - k));
        }
    }

    for (ll r = 1; r <= n; r++) {
        ll options[2] = {(r + 1) / 2, r / 2};

        for (ll long_r : options) {
            ll short_r = r - long_r;

            if ((n + short_r) % r == 0) {
                ll k = (n + short_r) / r;

                if (k >= 1) {
                    min_diff = min(min_diff, abs(r - k));
                }
            }
        }
    }

    cout << min_diff << "\n";

    return 0;
}