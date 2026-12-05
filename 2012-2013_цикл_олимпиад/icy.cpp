#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <functional>

const int INF = 1e9 + 7;

struct Node {
    int r, c, d;
    bool operator>(const Node& other) const {
        return d > other.d;
    }
};

int main() {
    freopen("icy.in", "r", stdin);
    freopen("icy.out", "w", stdout);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    int ar, ac, br, bc;
    std::cin >> ar >> ac >> br >> bc;
    --ar; --ac; --br; --bc;

    std::vector<std::string> type(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> type[i];
    }

    std::vector<std::vector<long long>> h(n, std::vector<long long>(m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cin >> h[i][j];
        }
    }

    std::vector<std::vector<int>> dist(n, std::vector<int>(m, INF));
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    dist[ar][ac] = 0;
    pq.push({ar, ac, 0});

    const int dr[] = {0, 0, 1, -1};
    const int dc[] = {1, -1, 0, 0};
    // djikstra
    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        if (curr.d > dist[curr.r][curr.c]) continue;
        if (curr.r == br && curr.c == bc) break;

        for (int i = 0; i < 4; ++i) {
            int nr = curr.r + dr[i];
            int nc = curr.c + dc[i];

            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;

            char t1 = type[curr.r][curr.c];
            char t2 = type[nr][nc];
            long long h1 = h[curr.r][curr.c];
            long long h2 = h[nr][nc];

            // логика
            if (t1 == 'B') {
                // из здания в соседнее здание или сугроб
                if (t2 == 'B' || t2 == 'S') {
                    if (dist[curr.r][curr.c] + 1 < dist[nr][nc]) {
                        dist[nr][nc] = dist[curr.r][curr.c] + 1;
                        pq.push({nr, nc, dist[nr][nc]});
                    }
                }
            } else if (t1 == 'S') {
                // из сугроба в здание, в сугроб/лед
                if (t2 == 'B' || ((t2 == 'S' || t2 == 'I') && h2 <= h1)) {
                    if (dist[curr.r][curr.c] + 1 < dist[nr][nc]) {
                        dist[nr][nc] = dist[curr.r][curr.c] + 1;
                        pq.push({nr, nc, dist[nr][nc]});
                    }
                }
            } else if (t1 == 'I') {
                // со льда в сугроб
                if (t2 == 'S' && h2 <= h1) {
                    if (dist[curr.r][curr.c] + 1 < dist[nr][nc]) {
                        dist[nr][nc] = dist[curr.r][curr.c] + 1;
                        pq.push({nr, nc, dist[nr][nc]});
                    }
                } 
                // со льда на лед
                else if (t2 == 'I' && h2 <= h1) {
                    if (h2 < h1) { 
                        // СКОЛЬЖЕНИЕ
                        int cr = nr, cc = nc;
                        int steps = 1;
                        bool broken = false;
                        while (true) {
                            int nxtr = cr + dr[i];
                            int nxtc = cc + dc[i];

                            // край карты
                            if (nxtr < 0 || nxtr >= n || nxtc < 0 || nxtc >= m) break;
                            // сугроб
                            if (type[nxtr][nxtc] == 'S') break;
                            // здание
                            if (type[nxtr][nxtc] == 'B') { broken = true; break; }
                            // лед выше текущего уровня
                            if (type[nxtr][nxtc] == 'I' && h[nxtr][nxtc] > h[cr][cc]) break;

                            cr = nxtr; cc = nxtc;
                            steps++;
                        }
                        if (!broken && dist[curr.r][curr.c] + steps < dist[cr][cc]) {
                            dist[cr][cc] = dist[curr.r][curr.c] + steps;
                            pq.push({cr, cc, dist[cr][cc]});
                        }
                    } else { 
                        // шаг по льду
                        if (dist[curr.r][curr.c] + 1 < dist[nr][nc]) {
                            dist[nr][nc] = dist[curr.r][curr.c] + 1;
                            pq.push({nr, nc, dist[nr][nc]});
                        }
                    }
                }
            }
        }
    }

    if (dist[br][bc] == INF) {
        std::cout << "Impossible" << std::endl;
    } else {
        std::cout << dist[br][bc] << std::endl;
    }

    return 0;
}