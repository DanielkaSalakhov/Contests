#include <iostream>
#include <vector>

// бегущая мигрень

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    std::vector<int> shots;

    for (int i = 1; i <= n; i += 2) {
        shots.push_back(i);
    }

    std::cout << shots.size() << "\n";

    for (int i = 0; i < shots.size(); ++i) {
        std::cout << shots[i] << (i == shots.size() - 1 ? "" : " ");
    }
    std::cout << "\n";

    return 0;
}