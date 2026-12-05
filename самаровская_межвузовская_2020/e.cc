#include <iostream>
#include <vector>
#include <cmath>

int main() {
    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int current_mana = 0;
    int min_mana = 0;

    for (int i : a) {
        current_mana += i;
        if (current_mana < min_mana) {
            min_mana = current_mana;
        }
    }

    std::cout << std::abs(min_mana) << std::endl;
}