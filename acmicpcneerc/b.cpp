#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    long long total_sum = 0;
    for (int i = 0; i < m; ++i) {
        long long s;
        std::cin >> s;
        total_sum += s;
    }

    int x = total_sum % n;

    std::cout << x << "\n";

    return 0;
}