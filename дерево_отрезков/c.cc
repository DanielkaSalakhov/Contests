#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>

const long long INF_NEG = -2147483648LL;

struct Query {
    int l, r;
    int q;
};

// Дерево для группового обновления (Range Max)
int T_max[400005];

void update_range(int ind, int L, int R, int i, int j, int val) {
    if (i > j) return;
    if (L == i && R == j) {
        T_max[ind] = std::max(T_max[ind], val);
        return;
    }
    int d = (L + R) / 2;
    update_range(ind * 2, L, std::min(j, d), i, std::min(j, d), val);
    update_range(ind * 2 + 1, d + 1, R, std::max(i, d + 1), j, val);
}

// Спускаем значения из узлов в листья, чтобы получить итоговый массив A
void push_down(int ind, int L, int R, int current_max, std::vector<int>& A) {
    current_max = std::max(current_max, T_max[ind]);
    if (L == R) {
        A[L] = current_max;
        return;
    }
    int d = (L + R) / 2;
    push_down(ind * 2, L, d, current_max, A);
    push_down(ind * 2 + 1, d + 1, R, current_max, A);
}

int T_min[400005];

void build_min(int ind, int L, int R, const std::vector<int>& A) {
    if (L == R) {
        T_min[ind] = A[L];
        return;
    }
    int d = (L + R) / 2;
    build_min(ind * 2, L, d, A);
    build_min(ind * 2 + 1, d + 1, R, A);
    T_min[ind] = std::min(T_min[ind * 2], T_min[ind * 2 + 1]);
}

int get_min(int ind, int L, int R, int i, int j) {
    if (L == i && R == j) return T_min[ind];
    int d = (L + R) / 2;
    if (j <= d) return get_min(ind * 2, L, d, i, j);
    else if (i > d) return get_min(ind * 2 + 1, d + 1, R, i, j);
    else return std::min(get_min(ind * 2, L, d, i, d), get_min(ind * 2 + 1, d + 1, R, d + 1, j));
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    //freopen("rmq.in", "r", stdin);
    //freopen("rmq.out", "w", stdout);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    std::vector<Query> queries(m);
    // инициализация
    for (int i = 0; i < 400005; ++i) T_max[i] = (int)INF_NEG;

    for (int i = 0; i < m; ++i) {
        std::cin >> queries[i].l >> queries[i].r >> queries[i].q;
        update_range(1, 1, n, queries[i].l, queries[i].r, queries[i].q);
    }

    // 1. Собираем массив A, удовлетворяющий условию "все элементы >= q"
    std::vector<int> A(n + 1);
    push_down(1, 1, n, (int)INF_NEG, A);

    build_min(1, 1, n, A);

    bool consistent = true;
    for (int i = 0; i < m; ++i) {
        if (get_min(1, 1, n, queries[i].l, queries[i].r) != queries[i].q) {
            consistent = false;
            break;
        }
    }

    if (consistent) {
        std::cout << "consistent\n";
        for (int i = 1; i <= n; ++i) {
            std::cout << A[i] << (i == n ? "" : " ");
        }
        std::cout << std::endl;
    } else {
        std::cout << "inconsistent\n";
    }

    return 0;
}