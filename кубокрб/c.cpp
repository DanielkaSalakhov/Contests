#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

typedef long long ll;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);

    ll n;
    cin >> n;

    vector<ll> a(n);

    for (ll i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<ll> prefixSum(n);

    prefixSum[0] = a[0];

    for (ll i = 1; i < n; i++) {
        prefixSum[i] = a[i] + prefixSum[i - 1];
    }

    map<ll, ll> count;

    for (ll i : prefixSum) {
        count[i]++;
    }

    ll maxCount = 0;

    for (auto [value, count2] : count) {
        maxCount = max(maxCount, count2);
    }

    cout << n - maxCount << '\n';

    return 0;
}
