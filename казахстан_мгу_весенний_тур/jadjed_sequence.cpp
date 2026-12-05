#include <iostream>

typedef long long ll;

int main() {
    int n;
    std::cin >> n;

    std::vector<ll> a(n);

    for (int i = 0; i < n; i++) {
        ll num;
        std::cin >> num;

        a[i] = num - i;
    }

    std::sort(a.begin(), a.end());

    ll median = a[n / 2];

    ll minimum_of_operations = 0;

    for (int i = 0; i < n; i++) {
        minimum_of_operations += std::abs(a[i] - median);
    }

    std::cout << minimum_of_operations << "\n";

    return 0;
}