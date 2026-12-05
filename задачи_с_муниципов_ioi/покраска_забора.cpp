#include <iostream>

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int T;
    std::cin >> T;

    while(T--) {
        long long ans = 0;

        int n;
        std::cin >> n;
        // если k == 1 => не будет зеленых досок
        for (long long k = 2; k <= n; k++) {
            // если a * k >= 0 => n - ak <= 0 => b <= 0
            // НО b >= 1
            // not >= is <
            for (long long a = 1; a * k < n; a++) {
                long long rem = n - a * k;
                if (rem <= 0) {
                    break;
                }
                // доски должно делиться нацело
                if (rem % (k - 1) != 0) {
                    continue;
                }
                // ak + b(k - 1) = n
                // b = n - ak/k-1
                long long b = rem / (k - 1);

                if (b >= 1) {
                    ans++;
                }
            }
        }
        std::cout << ans << std::endl;
    }

    return 0;
}