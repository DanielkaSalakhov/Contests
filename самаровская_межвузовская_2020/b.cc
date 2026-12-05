#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

typedef long long ll;

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, t;

    std::cin >> n >> t;

    std::vector<ll> cords(n);

    for (int i = 0; i < n; i++) {
        std::cin >> cords[i];
    }

    int bonus = 0;
    int l = 0;

    for (int r = 0; r < n; r++) {
        while (l <= r) {
            ll left_cord = cords[l];
            ll right_cord = cords[r];
            ll time = 0;

            if (left_cord >= 0) { // если отрезок справа от 0
                time = right_cord;
            } else if (right_cord <= 0) { // если отрезок слева от 0
                time = std::abs(left_cord);
            } else { // если 0 внутри отрезка
                time = std::min(std::abs(left_cord), std::abs(right_cord)) + std::abs(right_cord - left_cord);
            }

            if (time <= t) {
                break;
            }

            l++;
        }

        bonus = std::max(bonus, r - l + 1);
    }

    std::cout << bonus << "\n";

    return 0;
}