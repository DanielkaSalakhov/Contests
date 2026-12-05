#include <iostream>
#include <string>
#include <cstdio>

long long T[400005];

void update(int ind, int L, int R, int pos, long long val) {
    if (L == R) {
        T[ind] = val;
        return;
    }
    int d = (L + R) / 2;
    if (pos <= d) 
        update(ind * 2, L, d, pos, val);
    else 
        update(ind * 2 + 1, d + 1, R, pos, val);
    
    T[ind] = T[ind * 2] + T[ind * 2 + 1];
}

long long get_sum(int ind, int L, int R, int i, int j) {
    if (L == i && R == j)
        return T[ind];

    int d = (L + R) / 2;
    if (j <= d) 
        return get_sum(ind * 2, L, d, i, j);
    else if (i >= d + 1) 
        return get_sum(ind * 2 + 1, d + 1, R, i, j);
    else 
        return get_sum(ind * 2, L, d, i, d) + get_sum(ind * 2 + 1, d + 1, R, d + 1, j);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    //freopen("input.txt", "r", stdin);
    freopen("sum.in", "r", stdin);
    freopen("sum.out", "w", stdout);

    int n, k;
    std::cin >> n >> k;

    for (int q = 0; q < k; q++) {
        std::string type;
        std::cin >> type;

        if (type == "A") {
            int i;
            long long x;
            std::cin >> i >> x;
            update(1, 0, n - 1, i - 1, x);
        } else if (type == "Q") {
            int l, r;
            std::cin >> l >> r;
            std::cout << get_sum(1, 0, n - 1, l - 1, r - 1) << "\n";
        }
    }

    return 0;
}