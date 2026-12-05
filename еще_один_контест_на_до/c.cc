#include <iostream>
#include <vector>
#include <algorithm>

int f(int i) {
    return i & (i + 1);
}

void inc(std::vector<int>& t, int i, int delta, int n) {
    for (; i < n; i = (i | (i + 1))) {
        t[i] += delta;
    }
}

int sum(const std::vector<int>& t, int r) {
    int result = 0;
    while (r >= 0) {
        result += t[r];
        r = f(r) - 1;
    }
    return result;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    //freopen("input.txt", "r", stdin);

    int n;
    std::cin >> n;

    std::vector<int> a(n);
    std::vector<int> coords(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
        coords[i] = a[i];
    }

    // сжатие
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    for (int i = 0; i < n; i++) {
        a[i] = lower_bound(coords.begin(), coords.end(), a[i]) - coords.begin();
    }

    // 2. элементы слева > a[i]
    std::vector<int> t_left(n, 0);
    std::vector<long long> L(n);
    for (int i = 0; i < n; i++) {
        L[i] = i - sum(t_left, a[i]);
        inc(t_left, a[i], 1, n);
    }

    // 3. элементы справа < a[i]
    std::vector<int> t_right(n, 0);
    std::vector<long long> R(n);
    for (int i = n - 1; i >= 0; i--) {
        R[i] = sum(t_right, a[i] - 1);
        inc(t_right, a[i], 1, n);
    }

    long long total_weakness = 0;
    for (int i = 0; i < n; i++) {
        total_weakness += L[i] * R[i];
    }

    std::cout << total_weakness << "\n";

    return 0;
}