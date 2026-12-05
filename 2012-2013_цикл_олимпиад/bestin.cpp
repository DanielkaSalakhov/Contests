#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

typedef long long ll;

struct DSU {
    int anc[200500];
    int rank[200500];
    // данные для проверки на "площадь"
    int min_r[200500], max_r[200500], min_c[200500], max_c[200500];
    int nodes[200500], edges[200500];

    void init_node(int v, int r, int c) {
        anc[v] = v;
        rank[v] = 0;
        min_r[v] = max_r[v] = r;
        min_c[v] = max_c[v] = c;
        nodes[v] = 1;
        edges[v] = 0;
    }

    int get_leader(int v) {
        return anc[v] = (anc[v] == v ? v : get_leader(anc[v]));
    }

    bool is_rectangle(int v) {
        int root = get_leader(v);
        ll H = (ll)max_r[root] - min_r[root] + 1;
        ll W = (ll)max_c[root] - min_c[root] + 1;
        ll expected_v = H * W;
        ll expected_e = H * (W - 1) + W * (H - 1);
        return (nodes[root] == expected_v && edges[root] == expected_e);
    }

    void unite(int v, int u) {
        u = get_leader(u);
        v = get_leader(v);
        if (u == v) {
            edges[u]++; // - стена + к компоненте
            return;
        }
        if (rank[u] < rank[v]) std::swap(u, v);
        
        // объединяем характеристики
        anc[v] = u;
        nodes[u] += nodes[v];
        edges[u] += edges[v] + 1; // +1 за снесенную стену между ними
        min_r[u] = std::min(min_r[u], min_r[v]);
        max_r[u] = std::max(max_r[u], max_r[v]);
        min_c[u] = std::min(min_c[u], min_c[v]);
        max_c[u] = std::max(max_c[u], max_c[v]);
        
        if (rank[u] == rank[v]) rank[u]++;
    }
};

DSU dsu;
std::map<std::pair<int, int>, int> cell_to_id;
int next_id = 0;

int get_id(int r, int c) {
    if (cell_to_id.find({r, c}) == cell_to_id.end()) {
        cell_to_id[{r, c}] = next_id;
        dsu.init_node(next_id, r, c);
        return next_id++;
    }
    return cell_to_id[{r, c}];
}

int main() {
    freopen("bestin.in", "r", stdin);
    freopen("bestin.out", "w", stdout);

    int n, m, k;
    std::cin >> n >> m >> k;

    ll current_plazas = (ll)n * m;

    for (int i = 0; i < k; i++) {
        int r1, c1, r2, c2;
        std::cin >> r1 >> c1 >> r2 >> c2;

        int id1 = get_id(r1, c1);
        int id2 = get_id(r2, c2);

        int root1 = dsu.get_leader(id1);
        int root2 = dsu.get_leader(id2);

        // компоненты до объединения были площадями => вычитаем их из счета
        if (dsu.is_rectangle(root1)) current_plazas--;
        if (root1 != root2) {
            if (dsu.is_rectangle(root2)) current_plazas--;
        }

        dsu.unite(id1, id2);

        // eсли объединенная компонента стала площадью, добавляем её
        if (dsu.is_rectangle(dsu.get_leader(id1))) current_plazas++;

        std::cout << current_plazas << "\n";
    }

    return 0;
}