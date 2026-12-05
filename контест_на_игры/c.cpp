#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    cin >> n;

    ll totalXOR = 0;

    for (ll i = 0; i < n; i++) {
        ll x, m;
        cin >> x >> m;

        ll XORrange = 0;

        for (ll j = 0; j < m; j++) {
            XORrange ^= (x + j);
        }

        totalXOR ^= XORrange;
    }

    if (totalXOR != 0) {
        cout << "tolik\n";
    } else {
        cout << "bolik\n";
    }

    return 0;
}