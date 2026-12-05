#include <iostream>

int main() {
    long long x, y, w, s;
    std::cin >> x >> y >> w >> s;

    x = llabs(x);
    y = llabs(y);

    long long ans = (x + y) * w;

    long long d = std::min(x, y);
    long long r = llabs(x - y);
    ans = std::min(ans, d * s + r * w);

    if ((x + y) % 2 == 0) {
        ans = std::min(ans, std::max(x, y) * s);
    }

    std::cout << ans << "\n";
    return 0;
}