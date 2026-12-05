#include <iostream>
#include <vector>

int main() {
    freopen("versus.in", "r", stdin);
    freopen("versus.out", "w", stdout);

    int n;
    std::cin >> n;

    long long wins_a = 0;
    long long wins_b = 0;

    for (int i = 0; i < n; ++i) {
        int coord;
        std::cin >> coord;
        if (coord % 2 == 0) {
            wins_a++;
        } else {
            wins_b++;
        }
    }

    std::cout << wins_a * wins_b << "\n";

    return 0;
}