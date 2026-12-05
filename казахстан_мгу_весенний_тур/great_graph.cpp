#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

const int MAXN = 2000;
bool isPrime[4001];

void sieve() {
    std::fill(isPrime, isPrime + 4001, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= 4000; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= 4000; j += i)
                isPrime[j] = false;
        }
    }
}
// bfs
bool can(int a, int b, int n) {
    std::vector<bool> used(n + 1, false);
    std::queue<int> q;

    q.push(a);

    while (!q.empty()) {
        int p = q.front(); q.pop();
        if (p == b) return true;

        for (int x = 1; x <= n; x++) {
            if (!used[x] && isPrime[p + x]) {
                used[x] = true;
                q.push(x);
            }
        }
    }
    return false;
}

int main() {
    int a, b;
    std::cin >> a >> b;

    sieve();

    int left = 1, right = MAXN, ans = MAXN;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (can(a, b, mid)) {
            ans = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    std::cout << ans << std::endl;
    return 0;
}