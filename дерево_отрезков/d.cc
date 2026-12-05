#include <iostream>
#include <vector>

int T[800005];

int find_first(int ind, int L, int R, int qL) {
    if (T[ind] == (R - L + 1) || R < qL) {
        return -1;
    }

    if (L == R) {
        return L;
    }

    int d = L + (R - L) / 2;
    
    int res = find_first(ind * 2, L, d, qL);
    
    if (res == -1) {
        res = find_first(ind * 2 + 1, d + 1, R, qL);
    }
    
    return res;
}

void update(int ind, int L, int R, int pos, int val) {
    if (L == R) {
        T[ind] = val; // 1 - занято, 0 - свободно
        return;
    }
    int d = L + (R - L) / 2;
    if (pos <= d) {
        update(ind * 2, L, d, pos, val);
    } else {
        update(ind * 2 + 1, d + 1, R, pos, val);
    }
    T[ind] = T[ind * 2] + T[ind * 2 + 1];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    //freopen("input.txt", "r", stdin);
    freopen("exam.in", "r", stdin);
    freopen("exam.out", "w", stdout);

    int n;
    std::cin >> n;


    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;

        if (a > 0) {
            // студент пришел
            int desk = find_first(1, 1, 200000 - 1, a);
            std::cout << desk << "\n";
            update(1, 1, 200000 - 1, desk, 1);
        } else {
            // студент ушел
            update(1, 1, 200000 - 1, -a, 0);
        }
    }

    return 0;
}