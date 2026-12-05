#include <iostream>
#include <vector>
#include <algorithm>

long long A[100005];
long long T[4 * 100005];

void build(int ind, int L, int R) {
    if (L == R) {
        T[ind] = A[L];
        return;
    }
    int d = (L + R) / 2;
    build(ind * 2, L, d);
    build(ind * 2 + 1, d + 1, R);
    T[ind] = std::min(T[ind * 2], T[ind * 2 + 1]);
}

// поиск самого правого индекса j в диапазоне [qL, qR], где A[j] < val
int find_rightmost(int ind, int L, int R, int qL, int qR, long long val) {
    if (L > qR || R < qL || T[ind] >= val) {
        return -1;
    }
    // если лист то это кандидат
    if (L == R) {
        return L;
    }
    // пробуем в правой части
    int d = (L + R) / 2;
    int res = find_rightmost(ind * 2 + 1, d + 1, R, qL, qR, val);
    
    // если не нашли - в левой
    if (res == -1) {
        res = find_rightmost(ind * 2, L, d, qL, qR, val);
    }
    
    return res;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    //freopen("input.txt", "r", stdin);

    int n;
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        std::cin >> A[i];
    }

    build(1, 0, n - 1);

    for (int i = 0; i < n; i++) {
        int j = find_rightmost(1, 0, n - 1, i + 1, n - 1, A[i]);
        
        if (j == -1) {
            std::cout << -1 << (i == n - 1 ? "" : " ");
        } else {
            std::cout << j - i - 1 << (i == n - 1 ? "" : " ");
        }
    }
    std::cout << std::endl;

    return 0;
}