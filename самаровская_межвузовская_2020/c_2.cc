#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

struct Point {
    long long x, y;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n;
    long long k;
    std::cin >> n >> k;

    std::vector<Point> points(n);
    for (int i = 0; i < n; i++) {
        std::cin >> points[i].x >> points[i].y;
    }

    auto count_pairs = [&](long long dist) {
        std::vector<long long> u(n), v(n);
        for (int i = 0; i < n; ++i) {
            u[i] = points[i].x + points[i].y;
            v[i] = points[i].x - points[i].y;
        }
        std::sort(u.begin(), u.end());
        std::sort(v.begin(), v.end());

        long long cnt = 0;
        for (int i = 0; i < n; ++i) {
            cnt += std::upper_bound(u.begin(), u.end(), u[i] + dist) - std::lower_bound(u.begin(), u.end(), u[i] - dist) - 1;
            cnt += std::upper_bound(v.begin(), v.end(), v[i] + dist) - std::lower_bound(v.begin(), v.end(), v[i] - dist) - 1;
        }
        
        return cnt / 2;
    };

    long long left = 0, right = 4e8, answer = -1;
    while (left <= right) {
        long long mid = (left + right) / 2;
        if (count_pairs(mid) >= k) {
            answer = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    std::cout << answer << "\n";
}