#include <iostream>
#include <algorithm>
#include <vector>

typedef long long ll;

using namespace std;

void solve() {
    ll w, n;
    cin >> w >> n;

    vector<bool> canGo(n);

    for (int i = 0; i < n; i++) {
        ll x, h;
        cin >> x >> h;

        if (h - x >= w) {
            canGo[i] = true;
        } else {
            canGo[i] = false;
        }
    }

    ll count = 0;

    for (int i = 0; i < n; i++) {
        if (canGo[i]) {
            count++;
        }
    }

    ll ways = count * (count - 1) / 2;

    cout << ways << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    solve();
}