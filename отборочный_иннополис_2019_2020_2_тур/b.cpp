#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

bool check(ll n, ll k, ll m) {
    ll h = n / k;
    ll r = n % k;

    ll fullLayers = k * h * (h + 1) / 2;
    ll remainderLayers = r * (h + 1);

    if ((fullLayers + remainderLayers) <= m) {
        return true;
    } else {
        return false;
    }
}

void solve() {
    ll m, k;
    cin >> m >> k;

    ll left = 0;
    ll right = m;

    ll ans = 0;

    while (left <= right) {
        ll mid = right - (right - left) / 2;

        if (check(mid, k, m)) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }
}