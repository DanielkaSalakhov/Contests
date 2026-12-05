#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

const int INF = 1000000000;

int V, E, N, K;
std::vector<int> start_cities;
std::vector<std::vector<std::pair<int, int>>> adj;
std::vector<std::vector<int>> dists;

// для алгоритма Куна
std::vector<std::vector<int>> bip_adj; // слева команды, справа города
std::vector<int> match_city;           // с какой командой сопоставлен город
std::vector<int> used;

bool dfs_kun(int v) {
    if (used[v]) return false; // Если вершина уже посещена в текущем запуске — выходим
    used[v] = 1;               // Отмечаем как посещенную
    
    for (int to : bip_adj[v]) {
        if (match_city[to] == -1 || dfs_kun(match_city[to])) {
            match_city[to] = v;
            return true;
        }
    }
    return false;
}

// можно ли за время T занять >= K городов
bool check(int T) {
    // двудольный граф для текущего T
    bip_adj.assign(N, std::vector<int>());
    for (int i = 0; i < N; ++i) {
        for (int j = 1; j <= V; ++j) {
            if (dists[i][j] <= T) {
                bip_adj[i].push_back(j);
            }
        }
    }

    match_city.assign(V + 1, -1);
    int matching_size = 0;

    for (int i = 0; i < N; ++i) {
        std::fill(used.begin(), used.end(), 0); // чистим массив перед каждым поиском пути
        if (dfs_kun(i)) {
            matching_size++;
        }
    }

    return matching_size >= K;
}

void dijkstra(int team_idx, int start) {
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    dists[team_idx][start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dists[team_idx][u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dists[team_idx][u] + weight < dists[team_idx][v]) {
                dists[team_idx][v] = dists[team_idx][u] + weight;
                pq.push({dists[team_idx][v], v});
            }
        }
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::cin >> V >> E >> N >> K;

    start_cities.resize(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> start_cities[i];
    }

    adj.resize(V + 1);
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        std::cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dists.assign(N, std::vector<int>(V + 1, INF));
    for (int i = 0; i < N; ++i) {
        dijkstra(i, start_cities[i]);
    }

    used.assign(N, 0);

    int low = 0, high = 1731311;
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (check(mid)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    std::cout << ans << "\n";

    return 0;
}