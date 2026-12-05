#include <iostream>

typedef long long ll;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    ll k, n;
    cin >> k >> n;

    ll blocks = n / (k + 1);
    ll remainder = n % (k + 1);

    ll ans = k * blocks + remainder;

    cout << ans << "\n";
}