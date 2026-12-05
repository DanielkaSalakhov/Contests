#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
    }

    std::vector<long long> ones;
    std::vector<long long> even;
    std::vector<long long> odd;

    for (long long x : a) {
        if (x == 1) {
            ones.push_back(x);
        } else if (x % 2 == 0) {
            even.push_back(x);
        } else {
            odd.push_back(x);
        }
    }

    if (ones.size() >= 3) {
        std::cout << "-1 -1\n";
        return 0;
    }

    std::vector<long long> cam1;
    std::vector<long long> cam2;

    if (!ones.empty()) {
        cam2.push_back(1);
        bool used_one = false;
        for (long long x : a) {
            if (x == 1 && !used_one) {
                used_one = true;
                continue;
            }
            cam1.push_back(x);
        }
    } else {
        for (long long x : a) {
            if (x % 2 == 0) {
                cam1.push_back(x);
            } else {
                cam2.push_back(x);
            }
        }
    }

    std::cout << cam1.size() << " " << cam2.size() << "\n";
    for (long long x : cam1) std::cout << x << " ";
    std::cout << "\n";
    for (long long x : cam2) std::cout << x << " ";
    std::cout << "\n";

    return 0;
}
