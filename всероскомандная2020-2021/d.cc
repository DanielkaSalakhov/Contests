#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>

typedef long long ll;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    ll l;

    cin >> n >> l;

    vector<pair<ll, ll>> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].first >> points[i].second;
    }

    ll perimeter = 0;

    for (int i = 0; i < n; i++) {
        int next = (i + 1) % n;

        perimeter += abs(points[i].first - points[next].first) + abs(points[i].second - points[next].second);
    }

    double sqrt2 = sqrt(2.0);

    double ans = perimeter + 4.0 * sqrt2 * l;

    cout << fixed << setprecision(10) << ans << "\n";

    return 0;
}