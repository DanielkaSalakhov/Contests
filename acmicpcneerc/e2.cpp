#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Segment {
    char type;          // 'H' — горизонтальный, 'V' — вертикальный
    int fixed_coord;    // y для 'H', x для 'V'
    int min_var;        // минимальная переменная координата (min_x или min_y)
    int max_var;        // максимальная переменная координата (max_x или max_y)
    int x1, y1;         // начальная точка отрезка (направление движения поезда)
    int idx;            // индекс отрезка
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    cin >> n;

    vector<pair<int, int>> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].first >> p[i].second;
    }

    // вершин меньше 3х => самопересечений быть не может
    if (n <= 2) {
        int total_len = 0;
        for (int i = 0; i < n - 1; ++i) {
            total_len += abs(p[i+1].first - p[i].first) + abs(p[i+1].second - p[i].second);
        }
        cout << total_len << "\n";
        return 0;
    }

    vector<int> dist(n, 0);
    vector<Segment> segments;
    segments.reserve(n - 1);

    // билдим отрезки и считаем префиксные расстояния от начала путей
    for (int i = 0; i < n - 1; ++i) {
        int x1 = p[i].first, y1 = p[i].second;
        int x2 = p[i+1].first, y2 = p[i+1].second;
        int len = abs(x2 - x1) + abs(y2 - y1);
        dist[i+1] = dist[i] + len;

        Segment seg;
        seg.x1 = x1;
        seg.y1 = y1;
        seg.idx = i;
        if (y1 == y2) {
            seg.type = 'H';
            seg.fixed_coord = y1;
            seg.min_var = min(x1, x2);
            seg.max_var = max(x1, x2);
        } else {
            seg.type = 'V';
            seg.fixed_coord = x1;
            seg.min_var = min(y1, y2);
            seg.max_var = max(y1, y2);
        }
        segments.push_back(seg);
    }

    int ans = dist[n-1]; 
    int m = segments.size();

    for (int i = 0; i < m; ++i) {
        for (int j = i + 2; j < m; ++j) {
            const auto& s1 = segments[i];
            const auto& s2 = segments[j];

            // горизонтальный и вертикальный
            if (s1.type == 'H' && s2.type == 'V') {
                if (s1.min_var <= s2.fixed_coord && s2.fixed_coord <= s1.max_var &&
                    s2.min_var <= s1.fixed_coord && s1.fixed_coord <= s2.max_var) {
                    int d1 = abs(s2.fixed_coord - s1.x1);
                    int d2 = abs(s1.fixed_coord - s2.y1);
                    int p1_dist = dist[s1.idx] + d1;
                    int p2_dist = dist[s2.idx] + d2;
                    ans = min(ans, p2_dist - p1_dist);
                }
            } 
            // вертикальный и горизонтальный
            else if (s1.type == 'V' && s2.type == 'H') {
                if (s2.min_var <= s1.fixed_coord && s1.fixed_coord <= s2.max_var &&
                    s1.min_var <= s2.fixed_coord && s2.fixed_coord <= s1.max_var) {
                    int d1 = abs(s2.fixed_coord - s1.y1);
                    int d2 = abs(s1.fixed_coord - s2.x1);
                    int p1_dist = dist[s1.idx] + d1;
                    int p2_dist = dist[s2.idx] + d2;
                    ans = min(ans, p2_dist - p1_dist);
                }
            } 
            // два горизонтальных
            else if (s1.type == 'H' && s2.type == 'H') {
                if (s1.fixed_coord == s2.fixed_coord) {
                    int min_inter = max(s1.min_var, s2.min_var);
                    int max_inter = min(s1.max_var, s2.max_var);
                    if (min_inter <= max_inter) {
                        int x_int = min_inter; 
                        int d1 = abs(x_int - s1.x1);
                        int d2 = abs(x_int - s2.x1);
                        int p1_dist = dist[s1.idx] + d1;
                        int p2_dist = dist[s2.idx] + d2;
                        if (p1_dist != p2_dist) {
                            ans = min(ans, abs(p2_dist - p1_dist));
                        }
                    }
                }
            } 
            // два вертикальных
            else if (s1.type == 'V' && s2.type == 'V') {
                if (s1.fixed_coord == s2.fixed_coord) {
                    int min_inter = max(s1.min_var, s2.min_var);
                    int max_inter = min(s1.max_var, s2.max_var);
                    if (min_inter <= max_inter) {
                        int y_int = min_inter;
                        int d1 = abs(y_int - s1.y1);
                        int d2 = abs(y_int - s2.y1);
                        int p1_dist = dist[s1.idx] + d1;
                        int p2_dist = dist[s2.idx] + d2;
                        if (p1_dist != p2_dist) {
                            ans = min(ans, abs(p2_dist - p1_dist));
                        }
                    }
                }
            }
        }
    }

    cout << ans << "\n";
    return 0;
}