#include <iostream>
#include <vector>

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    const int FULL = (1 << 10) - 1;

    std::vector<long long> cnt(1 << 10, 0);

    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        
        int mask = 0;
        bool ok = true;

        if (x == 0) {
            mask = 1 << 0;
        } else {
            while (x > 0) {
                int d = x % 10;
                if (mask & (1 << d)) {
                    ok = false;
                    break;
                }
                mask |= (1 << d);
                x /= 10;
            }
        }

        if (ok) {
            cnt[mask]++;
        }
    }

    long long result = 0;

    for (int m = 0; m <= FULL; ++m) {
        int need = FULL ^ m;
        result += cnt[m] * cnt[need];
    }
    std::cout << result / 2 << std::endl;
}