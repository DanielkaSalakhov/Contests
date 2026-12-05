#include <iostream>
#include <vector>
#include <algorithm>

const int N = 100005;
int A[N];
int T[4 * N];

void build(int ind, int L, int R) {
    if (L == R) {
        T[ind] = A[L];
        return;
    }
    int d = (L + R) / 2;
    build(ind * 2, L, d);
    build(ind * 2 + 1, d + 1, R);
    T[ind] = std::max(T[ind * 2], T[ind * 2 + 1]);
}

int get_max(int ind, int L, int R, int i, int j) {
    if (L == i && R == j)
        return T[ind];

    int d = (L + R) / 2;
    if (j <= d) 
        return get_max(ind * 2, L, d, i, j);
    else if (i >= d + 1) 
        return get_max(ind * 2 + 1, d + 1, R, i, j);
    else 
        return std::max(get_max(ind * 2, L, d, i, d), get_max(ind * 2 + 1, d + 1, R, d + 1, j));
}

bool check(int l, int n, long long W) {
    long long total_width = 0;
    int columns = 0;

    for (int i = 0; i < n; i += l) {
        int r = std::min(i + l - 1, n - 1);
        total_width += get_max(1, 0, n - 1, i, r);
        columns++;
    }

    total_width += (columns - 1);

    return total_width <= W;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    int n;
    long long w;
    std::cin >> n >> w;

    for (int i = 0; i < n; i++) {
        std::cin >> A[i];
    }

    build(1, 0, n - 1);

    int ans = n;
    for (int l = 1; l <= n; l++) {
        if (check(l, n, w)) {
            ans = l;
            break;
        }
    }

    std::cout << ans << std::endl;

    return 0;
}