#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t;
    std::cin >> t;

    while (t--) {
        int n;
        std::cin >> n;

        std::vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            std::cin >> a[i];
        }

        std::sort(a.begin(), a.end());

        long long ans = 0;

        for (int j = 0; j < n; j++) {
            long long left = 0;
            long long right = 0;

            for (int i = 0; i < j; i++) {
                if (a[i] < a[j]) left++;
            }

            for (int k = j + 1; k < n; k++) {
                if (a[k] > a[j]) right++;
            }

            ans += left * right;
        }

        std::cout << ans << '\n';
    }
}
