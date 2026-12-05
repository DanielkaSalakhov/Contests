#include <iostream>
#include <algorithm>
#include <vector>

typedef long long ll;

using namespace std;

void solve() {
    ll a, b, c, d;
    cin >> a >> b >> c >> d;

    ll ans = -1;

    auto update_ans = [&](ll side) {
        if (ans == -1 || side < ans) {
            ans = side;
        }
    };

    // 1
    {
        ll w1 = a, h1 = b, w2 = c, h2 = d;
        update_ans(max(w1 + w2, max(h1, h2))); // по горизонтали
        update_ans(max(max(w1, w2), h1 + h2)); // по вертикали
    }

    // 2
    {
        ll w1 = a, h1 = b, w2 = d, h2 = c;
        update_ans(max(w1 + w2, max(h1, h2)));
        update_ans(max(max(w1, w2), h1 + h2));
    }

    // 3
    {
        ll w1 = b, h1 = a, w2 = c, h2 = d;
        update_ans(max(w1 + w2, max(h1, h2)));
        update_ans(max(max(w1, w2), h1 + h2));
    }

    // 4
    {
        ll w1 = b, h1 = a, w2 = d, h2 = c;
        update_ans(max(w1 + w2, max(h1, h2)));
        update_ans(max(max(w1, w2), h1 + h2));
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);

    solve();
}