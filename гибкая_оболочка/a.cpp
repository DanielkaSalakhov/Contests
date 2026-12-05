#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    cin >> n;

    ll min_x = 2000000, max_x = -2000000;
    ll min_y = 2000000, max_y = -2000000;
    ll min_s = 4000000, max_s = -4000000; // s = x + y
    // диагональная ось, которая идет из нижнего левого угла в верхний правый
    ll min_d = 4000000, max_d = -4000000; // d = x - y
    // диагональная ось, которая идет из верхнего левого угла в нижний правый

    for (int i = 0; i < n; ++i) {
        ll x, y;
        cin >> x >> y;
        min_x = min(min_x, x);
        max_x = max(max_x, x);
        min_y = min(min_y, y);
        max_y = max(max_y, y);
        min_s = min(min_s, x + y);
        max_s = max(max_s, x + y);
        min_d = min(min_d, x - y);
        max_d = max(max_d, x - y);
    }

    ll total_perimeter = 2 * (max_x - min_x + 2) + 2 * (max_y - min_y + 2);

    // сколько шагов можно сэкономить за счет диагоналей
    ll cut_top_right = max_x + max_y - max_s + 1;
    ll cut_bottom_left = min_s - min_x - min_y + 1;
    ll cut_top_left = min_d - min_x + max_y + 1;
    ll cut_bottom_right = max_x - min_y - max_d + 1;

    ll ans = total_perimeter - cut_top_right - cut_bottom_left - cut_top_left - cut_bottom_right;

    cout << ans << "\n";

    return 0;
}