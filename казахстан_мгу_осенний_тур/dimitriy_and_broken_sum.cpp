#include <cmath>
#include <iomanip>
#include <iostream>
#include <queue>
#include <vector>

struct Point {
    double x, y, z;
};

double distance(const Point& a, const Point& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double dz = a.z - b.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

bool can(double L, const std::vector<std::vector<double>>& d, int M, double K) {
    const double INF = 1e18;
    std::vector<double> dist(M, INF);

    std::priority_queue<std::pair<double, int>,
                        std::vector<std::pair<double, int>>,
                        std::greater<std::pair<double, int>>> pq;
    // dijkstraaaa
    dist[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {
        auto [cd, v] = pq.top();
        pq.pop();

        if (cd > dist[v]) continue;

        for (int u = 0; u < M; u++) {
            if (d[v][u] <= L) {
                double nd = cd + d[v][u];
                if (nd < dist[u]) {
                    dist[u] = nd;
                    pq.push({nd, u});
                }
            }
        }
    }

    return dist[M - 1] <= K; // finished
}

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int A;
    double K;
    std::cin >> A >> K;

    int N;
    std::cin >> N;

    std::vector<Point> points;
    points.push_back({0, 0, 0}); // start
    for (int i = 0; i < N; i++) {
        Point t;
        std::cin >> t.x >> t.y >> t.z;
        points.push_back(t);
    }
    points.push_back({(double)A, (double)A, (double)A}); // end, сишные касты даааа

    int M = points.size();

    std::vector<std::vector<double>> d(M, std::vector<double>(M));
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            d[i][j] = distance(points[i], points[j]);
        }
    }

    double low = 0, high = sqrt(3.0) * A;
    for (int it = 0; it < 60; it++) {
        double mid = (low + high) / 2;
        if (can(mid, d, M, K)) {
            high = mid;
        } else {
            low = mid;
        }
    }

    if (!can(high, d, M, K)) {
        std::cout << -1 << std::endl;
    } else {
        std::cout << std::fixed << std::setprecision(3) << high << std::endl;
    }

    return 0;
}
