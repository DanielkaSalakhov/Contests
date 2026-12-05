#include <iostream>
#include <vector>
#include <algorithm>
#include <deque>

const int MAXIC = 100005;
const int SQRT = 320; // ~sqrt(MAXIC)
const int COUNT_SQRT = MAXIC / SQRT + 5;

int n;

std::deque<int> sqrts[COUNT_SQRT];
int cnt[COUNT_SQRT][MAXIC];

void shift(int l, int r) {
    if (l == r) return;

    int block_l = l / SQRT; // блок для l, блок в котором находится l
    int block_r = r / SQRT; // блок для r, блок в котором находится r

    int position_l = l % SQRT; // позиция внутри блока для l
    int position_r = r % SQRT; // позиция внутри блока для r

    int value = sqrts[block_r][position_r]; // значение r, которое нужно переместить в l
    cnt[block_r][value]--;
    sqrts[block_r].erase(sqrts[block_r].begin() + position_r); // удаляем элемент r из его блока

    sqrts[block_l].insert(sqrts[block_l].begin() + position_l, value); // вставляем элемент в блок l
    cnt[block_l][value]++;

    for (int i = block_l; i < block_r; ++i) { // продвигаем элементы между блоками
        int back_val = sqrts[i].back();
        sqrts[i].pop_back();
        cnt[i][back_val]--;

        sqrts[i + 1].push_front(back_val);
        cnt[i + 1][back_val]++;
    }
}

int query(int l, int r, int k) {
    int block_l = l / SQRT; // блок для l
    int block_r = r / SQRT; // блок для r

    int position_l = l % SQRT; // позиция внутри блока для l
    int position_r = r % SQRT; // позиция внутри блока для r

    int result = 0;

    if (block_l == block_r) { // если l и r в одном блоке
        for (int i = position_l; i <= position_r; i++) {
            if (sqrts[block_l][i] == k) {
                result++;
            }
        }
        return result;
    }

    for (int i = position_l; i < sqrts[block_l].size(); i++) { // считаем в блоке l
        if (sqrts[block_l][i] == k) {
            result++;
        }
    }

    for (int i = 0; i <= position_r; i++) { // считаем в блоке r
        if (sqrts[block_r][i] == k) {
            result++;
        }
    }

    for (int i = block_l + 1; i < block_r; i++) { // считаем в полных блоках между ними
        result += cnt[i][k];
    }

    return result;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    std::cin >> n;

    std::vector<int> a(n);

    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
        sqrts[i / SQRT].push_back(a[i]);
        cnt[i / SQRT][a[i]]++;
    }

    int q;
    std::cin >> q;

    int lastans = 0;

    while (q--) {
        int type;
        std::cin >> type;

        if (type == 1) {
            int l_raw, r_raw;
            std::cin >> l_raw >> r_raw;
            int l = ((l_raw + lastans - 1) % n);
            int r = ((r_raw + lastans - 1) % n);
            if (l > r) std::swap(l, r);

            shift(l, r);
        } else {
            int l_raw, r_raw, k_raw;
            std::cin >> l_raw >> r_raw >> k_raw;
            int l = ((l_raw + lastans - 1) % n);
            int r = ((r_raw + lastans - 1) % n);
            int k = ((k_raw + lastans - 1) % n) + 1;
            if (l > r) std::swap(l, r);

            lastans = query(l, r, k);
            std::cout << lastans << "\n";
        }
    }
}