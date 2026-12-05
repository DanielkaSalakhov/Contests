#include <iostream>
#include <vector>

int main() {
    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int N;
    std::cin >> N;

    std::vector<long long> a(N);
    for (int i = 0; i < N; i++) {
        std::cin >> a[i];
    }

    std::vector<long long> gaps(N - 1); // промежутки
    for (int i = 0; i + 1 < N; i++) {
        gaps[i] = a[i + 1] - a[i];
    }

    int Q;
    std::cin >> Q;

    for (int i = 0; i < Q; i++) {
        char command;
        int curtain;
        std::cin >> command >> curtain;

        int k = curtain - 1;

        if (command == 'R') {
            if (k == N - 1 || a[k] + 1 < a[k + 1]) {
                a[k]++;
                if (k > 0) gaps[k - 1]++;
                if (k < N - 1) gaps[k]--;
            }
        } else {
            if (k == 0 || a[k] - 1 > a[k - 1]) {
                a[k]--;
                if (k > 0) gaps[k - 1]--;
                if (k < N - 1) gaps[k]++;
            }
        }

        auto ans = *std::max_element(gaps.begin(), gaps.end());
        std::cout << ans << "\n";
    }

    // for (auto i : gaps) {
    //     std::cout << i << " ";
    // }
}