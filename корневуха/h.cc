#include <algorithm>
#include <cmath>
#include <iostream>
#include <queue>
#include <vector>

const int INF = 10000000000;

struct Cell {
    int row, col;
};

// для приоритетной очереди
struct Node {
    int dist;
    int row, col;

    // чтобы сверху был наименьший dist
    bool operator>(const Node& other) const { return dist > other.dist; }
};

void dijkstra(int n, int m, const std::vector<Cell>& prev_cells, const std::vector<std::vector<int>>& dp, std::vector<std::vector<int>>& dists) {
    for (int i = 0; i < n; ++i) {
        std::fill(dists[i].begin(), dists[i].end(), INF);
    }

    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    // все стартовые точки из предыдущего слоя
    for (const auto& cell : prev_cells) {
        dists[cell.row][cell.col] = dp[cell.row][cell.col];
        pq.push({dists[cell.row][cell.col], cell.row, cell.col});
    }

    const int delta_row[] = {0, 0, 1, -1};
    const int delta_col[] = {1, -1, 0, 0};

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        if (current.dist > dists[current.row][current.col]) {
            continue;
        }

        for (int i = 0; i < 4; ++i) {
            int new_row = current.row + delta_row[i];
            int new_col = current.col + delta_col[i];

            if (new_row >= 0 && new_row < n && new_col >= 0 && new_col < m) {
                if (dists[new_row][new_col] > current.dist + 1) {
                    dists[new_row][new_col] = current.dist + 1;
                    pq.push({dists[new_row][new_col], new_row, new_col});
                }
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, p;
    std::cin >> n >> m >> p;

    // сортируем ячейки по типам сундуков
    std::vector<std::vector<Cell>> types(p + 1);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int val;
            std::cin >> val;
            types[val].push_back({i, j});
        }
    }

    std::vector<std::vector<int>> dp(n, std::vector<int>(m, INF));

    std::vector<std::vector<int>> dists(n, std::vector<int>(m, INF));

    // сундук доступен сразу за row+col ходов
    for (const auto& cell : types[1]) {
        dp[cell.row][cell.col] = cell.row + cell.col;
    }

    for (int k = 2; k <= p; ++k) {
        const auto& prev_layer = types[k - 1];
        const auto& curr_layer = types[k];

        if (static_cast<long long>(prev_layer.size()) * curr_layer.size() > n * m) {
            // если слишком много пар, используем алгоритм Дейкстры
            dijkstra(n, m, prev_layer, dp, dists);
            for (const auto& cell : curr_layer) {
                dp[cell.row][cell.col] = dists[cell.row][cell.col];
            }
        } else {
            // прямой перебор
            for (const auto& curr : curr_layer) {
                for (const auto& prev : prev_layer) {
                    int manhattan = std::abs(curr.row - prev.row) + std::abs(curr.col - prev.col);
                    dp[curr.row][curr.col] = std::min(dp[curr.row][curr.col], dp[prev.row][prev.col] + manhattan);
                }
            }
        }
    }

    Cell final_chest = types[p][0];
    std::cout << dp[final_chest.row][final_chest.col] << "\n";

    return 0;
}