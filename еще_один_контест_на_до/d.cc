#include <algorithm>
#include <iostream>
#include <vector>

const int INF = 1000000000;

int A[100005];
int T[4 * 100005];

struct Rook {
    int x, y;
};

struct Query {
    int x1, y1, x2, y2, id;
};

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

void update(int ind, int L, int R, int pos, int val) {
    if (L == R) {
        T[ind] = val;
        return;
    }
    int d = (L + R) / 2;
    if (pos <= d)
        update(ind * 2, L, d, pos, val);
    else
        update(ind * 2 + 1, d + 1, R, pos, val);
    T[ind] = std::min(T[ind * 2], T[ind * 2 + 1]);
}

int get_min(int ind, int L, int R, int i, int j) {
    if (L == i && R == j) return T[ind];

    int d = (L + R) / 2;
    if (j <= d)
        return get_min(ind * 2, L, d, i, j);
    else if (i >= d + 1)
        return get_min(ind * 2 + 1, d + 1, R, i, j);
    else
        return std::min(get_min(ind * 2, L, d, i, d),
                        get_min(ind * 2 + 1, d + 1, R, d + 1, j));
}

void run_check(int limit_x, int limit_y, int q, const std::vector<Rook>& rks, const std::vector<Query>& qs, std::vector<bool>& result) {
    // обнуляем массив A
    for (int i = 0; i <= limit_x; ++i) {
        A[i] = 0;
    }
    build(1, 1, limit_x);

    // ладьи по Y
    std::vector<std::vector<int>> rooks_at(limit_y + 1);
    for (const auto& r : rks) {
        rooks_at[r.y].push_back(r.x);
    }

    // запросы по правой границе Y2
    std::vector<std::vector<int>> queries_at(limit_y + 1);
    for (int i = 0; i < q; ++i) {
        queries_at[qs[i].y2].push_back(i);
    }

    // идем прямой по полю
    for (int curr_y = 1; curr_y <= limit_y; ++curr_y) {
        for (int x_pos : rooks_at[curr_y]) {
            update(1, 1, limit_x, x_pos, curr_y);
        }
        // обрабатываем запросы сверху вниз по мере их появления
        for (int q_idx : queries_at[curr_y]) {
            // если самая старая ладья в диапазоне x1-x2 находится не левее чем y1 нашего прямоугольника
            if (get_min(1, 1, limit_x, qs[q_idx].x1, qs[q_idx].x2) >= qs[q_idx].y1) {
                result[qs[q_idx].id] = true;
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m, k, q;
    std::cin >> n >> m >> k >> q;

    std::vector<Rook> rooks(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> rooks[i].x >> rooks[i].y;
    }

    std::vector<Query> queries(q);
    for (int i = 0; i < q; ++i) {
        std::cin >> queries[i].x1 >> queries[i].y1 >> queries[i].x2 >> queries[i].y2;
        queries[i].id = i;
    }

    std::vector<bool> result(q, false);
    // проверяем горизонтально
    run_check(n, m, q, rooks, queries, result);

    std::vector<Rook> rooks_rev = rooks;
    for (auto& r : rooks_rev) std::swap(r.x, r.y);
    // меняем x и y
    std::vector<Query> queries_rev = queries;
    for (auto& query : queries_rev) {
        std::swap(query.x1, query.y1);
        std::swap(query.x2, query.y2);
    }
    // проверяем вертикально
    run_check(m, n, q, rooks_rev, queries_rev, result);

    for (int i = 0; i < q; ++i) {
        std::cout << (result[i] ? "YES" : "NO") << "\n";
    }

    return 0;
}