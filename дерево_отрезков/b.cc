#include <iostream>
#include <algorithm>
#include <cstdio>
#include <vector>

const int N = 100005;
const int INF = 1e9;

struct Node {
    int min_v;
    int max_v;
};

int A[N];
Node T[4 * N];

Node merge(Node a, Node b) {
    return { std::min(a.min_v, b.min_v), std::max(a.max_v, b.max_v) };
}

void build(int ind, int L, int R) {
    if (L == R) {
        T[ind] = {A[L], A[L]};
        return;
    }
    int d = (L + R) / 2;
    build(ind * 2, L, d);
    build(ind * 2 + 1, d + 1, R);
    T[ind] = merge(T[ind * 2], T[ind * 2 + 1]);
}

void update(int ind, int L, int R, int pos, int val) {
    if (L == R) {
        T[ind] = { val, val };
        return;
    }
    int d = (L + R) / 2;
    if (pos <= d) update(ind * 2, L, d, pos, val);
    else update(ind * 2 + 1, d + 1, R, pos, val);
    T[ind] = merge(T[ind * 2], T[ind * 2 + 1]);
}

Node get_res(int ind, int L, int R, int i, int j) {
    if (L == i && R == j)
        return T[ind];

    int d = (L + R) / 2;
    if (j <= d) return get_res(ind * 2, L, d, i, j);
    else if (i >= d + 1) return get_res(ind * 2 + 1, d + 1, R, i, j);
    else {
        return merge(get_res(ind * 2, L, d, i, d), get_res(ind * 2 + 1, d + 1, R, d + 1, j));
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::freopen("input.txt", "r", stdin);
    //std::freopen("rvq.in", "r", stdin);
    //std::freopen("rvq.out", "w", stdout);

    for (long long i = 1; i <= 100000; i++) {
        A[i] = (int)((i * i) % 12345 + (i * i * i) % 23456);
    }

    int k;
    std::cin >> k;

    build(1, 1, 100000);

    for (int q = 0; q < k; q++) {
        int x, y;
        std::cin >> x >> y;

        if (x > 0) {
            Node res = get_res(1, 1, 100000, x, y);
            std::cout << res.max_v - res.min_v << "\n";
        } else {
            update(1, 1, 100000, -x, y);
        }
    }

    return 0;
}