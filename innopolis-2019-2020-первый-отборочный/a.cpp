#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int a, b, x;
    cin >> a >> b >> x;

    // t = 100 * n / (n + m)

    int ans = 0;

    for (int k1 = 0; k1 * a < 1000; k1++) {
        for (int k2 = 0; k2 * b < 1000; k2++) {
            int n = k1 * a;
            int m = k2 * b;

            int total = n + m;
            if (total == 0 || total > 1000) continue;

            if (100 * n == x * total) {
                ans = max(ans, total);
            }
        }
    }

    cout << ans << "\n";
}