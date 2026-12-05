#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int a, b, c, d;
    std::cin >> a >> b >> c >> d;

    if (a + b == c + d) {
        std::cout << "YES\n";
    } else if (a + c == b + d) {
        std::cout << "YES\n";
    } else if (a + d == b + c) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}