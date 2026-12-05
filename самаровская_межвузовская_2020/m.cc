#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    long long current_time = 0;

    for (int i = 0; i < n; i++) {
        int t, d;
        std::cin >> t >> d;

        if (t > current_time) {
            current_time = t + d;
        } else {
            current_time += d;
        }
    }

    std::cout << current_time << "\n";
}