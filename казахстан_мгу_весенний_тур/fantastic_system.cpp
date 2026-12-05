#include <iostream>
#include <unordered_map>

std::unordered_map<long long, long long> D;

long long get_dp(long long n) {
    if (n < 0) return 0;
    if (n == 0) return 1;
    if (D.count(n)) return D[n];

    long long res;
    if (n & 1) {
        res = get_dp((n - 1) / 2);
    } else {
        res = get_dp(n / 2) + get_dp((n - 2) / 2);
    }

    D[n] = res;
    return res;
}

int main() {
    long long x;
    std::cin >> x;
    std::cout << get_dp(x) << "\n";
    return 0;
}
