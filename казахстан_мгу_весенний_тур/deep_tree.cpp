#include <iostream>
#include <numeric>

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b) {
        a %= b;
        std::swap(a, b);
    }
    return a;
}

int main() {
    ll p, q;
    if (!(std::cin >> p >> q)) return 0;

    if (gcd(p, q) != 1) {
        std::cout << -1 << "\n";
        return 0;
    }

    ll clicks = 0;
    while (p > 1 || q > 1) {
        if (p > q) {
            // если q = 1 => p != 0
            if (q == 1) {
                clicks += (p - 1);
                p = 1;
            } else {
                clicks += (p / q);
                p %= q;
            }
        } else {
            // q > p
            if (p == 1) {
                clicks += (q - 1);
                q = 1;
            } else {
                clicks += (q / p);
                q %= p;
            }
        }
    }

    std::cout << clicks << "\n";
    return 0;
}