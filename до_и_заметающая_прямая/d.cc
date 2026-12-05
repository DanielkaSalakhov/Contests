#include <algorithm>
#include <iostream>
#include <vector>

struct Slave {
    int l, v, r, id;
};

struct Node {
    int maxVal;
    int lazy;
} tree[4 * 300005];

// используем ленивое обновление, те делаем пометку на отрезке вместо того чтобы
// к каждому листу прибавлять 1
// проталкивание
void push(int v) {
    if (tree[v].lazy != 0) {
        tree[2 * v].maxVal += tree[v].lazy;
        tree[2 * v].lazy += tree[v].lazy;
        tree[2 * v + 1].maxVal += tree[v].lazy;
        tree[2 * v + 1].lazy += tree[v].lazy;
        tree[v].lazy = 0;
    }
}

// древо отрезков идет по шкале скилла

void update(int v, int targetLeft, int targetRight, int l, int r, int add) {
    if (l > r) return;
    if (l == targetLeft && r == targetRight) {
        tree[v].maxVal += add;
        tree[v].lazy += add;
    } else {
        push(v);
        int targetMid = (targetLeft + targetRight) / 2;
        update(2 * v, targetLeft, targetMid, l, std::min(r, targetMid), add);
        update(2 * v + 1, targetMid + 1, targetRight,
               std::max(l, targetMid + 1), r, add);
        tree[v].maxVal = std::max(tree[2 * v].maxVal, tree[2 * v + 1].maxVal);
    }
}

std::pair<int, int> query(int v, int targetLeft, int targetRight, int l, int r) {
    if (l > r) return {-1, -1};
    if (targetLeft == targetRight) return {tree[v].maxVal, targetLeft};
    push(v);
    int targetMid = (targetLeft + targetRight) / 2;
    if (tree[2 * v + 1].maxVal >= tree[2 * v].maxVal)
        return query(2 * v + 1, targetMid + 1, targetRight, std::max(l, targetMid + 1), r);
    else
        return query(2 * v, targetLeft, targetMid, l, std::min(r, targetMid));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;
    std::vector<Slave> slaves(n);
    for (int i = 0; i < n; i++) {
        std::cin >> slaves[i].l >> slaves[i].v >> slaves[i].r;
        slaves[i].id = i + 1;
    }

    std::sort(slaves.begin(), slaves.end(), [](const Slave& a, const Slave& b) {
        return a.l < b.l;
    });

    int bestM = 0, bestVMin = -1, bestVMax = -1;

    for (int i = 0; i < n; i++) {
        update(1, 1, 300005, slaves[i].v, slaves[i].r, 1);

        if (i == n - 1 || slaves[i].l != slaves[i + 1].l) {
            std::pair<int, int> res = query(1, 1, 300005, slaves[i].l, 300005);
            if (res.first > bestM) {
                bestM = res.first;
                bestVMin = slaves[i].l;
                bestVMax = res.second;
            }
        }
    }

    std::cout << bestM << "\n";
    std::vector<int> resultIds;
    for (int i = 0; i < n; i++) {
        if (slaves[i].l <= bestVMin && slaves[i].r >= bestVMax && slaves[i].v >= bestVMin && slaves[i].v <= bestVMax) {
            resultIds.push_back(slaves[i].id);
        }
    }

    for (int i = 0; i < resultIds.size(); i++) {
        std::cout << resultIds[i] << (i == resultIds.size() - 1 ? "" : " ");
    }
    std::cout << "\n";

    return 0;
}