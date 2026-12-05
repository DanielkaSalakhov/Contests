#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

struct Kabum {
    double x;
    double y;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int q;
    double m;
    cin >> q >> m;

    vector<Kabum> kabums;
    int last_success = 0;

    for (int i = 1; i <= q; ++i) {
        int k;
        ll a, b;
        cin >> k >> a >> b;

        // Дешифровка параметров по условию задачи
        ll real_a = (a + last_success) % 1000000 + 1;
        ll real_b = (b + last_success) % 1000000 + 1;

        if (k == 1) {
            kabums.push_back({(double)real_a, (double)real_b});
        } else {
            double t = real_a;
            double h = real_b;

            bool can_win = false;

            if (kabums.empty()) {
                cout << "NO\n";
                continue;
            }

            for (int s1 = 0; s1 < kabums.size(); ++s1) {
                for (int s2 = s1; s2 < kabums.size(); ++s2) {
                    double x1 = kabums[s1].x, y1 = kabums[s1].y;
                    double x2 = kabums[s2].x, y2 = kabums[s2].y;
                    // первое по максимому
                    double max_z1 = min(t, m / y1);
                    if (max_z1 * x1 >= h) {
                        can_win = true;
                        break;
                    }
                    // второе по максимому
                    double max_z2 = min(t, m / y2);
                    if (max_z2 * x2 >= h) {
                        can_win = true;
                        break;
                    }

                    // комбинация двух заклинаний
                    // {z1 + z2 = t
                    // {z1 * y1 + z2 * y2 = m
                    double det = y1 - y2;
                    if (abs(det) > 1e-9) {
                        double z1 = (m - t * y2) / det;
                        double z2 = t - z1;

                        if (z1 >= 0 && z2 >= 0) {
                            double damage = z1 * x1 + z2 * x2;
                            if (damage >= h) {
                                can_win = true;
                                break;
                            }
                        }
                    }
                }
                if (can_win) break;
            }

            if (can_win) {
                cout << "YES\n";
                last_success = i;
            } else {
                cout << "NO\n";
            }
        }
    }

    return 0;
}