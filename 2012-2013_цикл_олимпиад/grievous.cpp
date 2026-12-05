#include <iostream>
#include <cmath>

int main() {
    freopen("grievous.in", "r", stdin);
    freopen("grievous.out", "w", stdout);

    long long n, t, m;
    std::cin >> n >> t >> m;

    // m/2^n - минимальная порция времени => if (t * mult) % m == 0 то пищем yes

    long long mult = 1LL << n; // 2 в степени n

    if ((t * mult) % m == 0) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}