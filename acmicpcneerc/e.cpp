#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    long long x, y;
};

struct Segment {
    Point start, end;
    long long dist_start;
    long long length;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    cin >> n;
    
    vector<Point> points(n);
    for (int i = 0; i < n; ++i) {
        cin >> points[i].x >> points[i].y;
    }

    vector<Segment> segments;
    long long total_length = 0;
    for (int i = 0; i < n - 1; ++i) {
        long long len = abs(points[i].x - points[i + 1].x) + abs(points[i].y - points[i + 1].y);
        segments.push_back({points[i], points[i + 1], total_length, len});
        total_length += len;
    }

    long long max_train_length = total_length;

    for (int i = 0; i < segments.size(); ++i) {
        for (int j = i + 2; j < segments.size(); ++j) {
            long long x_min1 = min(segments[i].start.x, segments[i].end.x);
            long long x_max1 = max(segments[i].start.x, segments[i].end.x);
            long long y_min1 = min(segments[i].start.y, segments[i].end.y);
            long long y_max1 = max(segments[i].start.y, segments[i].end.y);

            long long x_min2 = min(segments[j].start.x, segments[j].end.x);
            long long x_max2 = max(segments[j].start.x, segments[j].end.x);
            long long y_min2 = min(segments[j].start.y, segments[j].end.y);
            long long y_max2 = max(segments[j].start.y, segments[j].end.y);

            bool is_i_horiz = (segments[i].start.y == segments[i].end.y);
            bool is_j_horiz = (segments[j].start.y == segments[j].end.y);

            // 2 отрезка горизонтальные
            if (is_i_horiz && is_j_horiz) {
                if (segments[i].start.y == segments[j].start.y) {
                    long long min_x = max(x_min1, x_min2);
                    long long max_x = min(x_max1, x_max2);
                    if (min_x <= max_x) {
                        for (long long curr_x = min_x; curr_x <= max_x; ++curr_x) {
                            long long d1 = segments[i].dist_start + abs(curr_x - segments[i].start.x);
                            long long d2 = segments[j].dist_start + abs(curr_x - segments[j].start.x);
                            max_train_length = min(max_train_length, abs(d2 - d1));
                        }
                    }
                }
            } 
            // 2 отрезка вертикальные
            else if (!is_i_horiz && !is_j_horiz) {
                if (segments[i].start.x == segments[j].start.x) {
                    long long min_y = max(y_min1, y_min2);
                    long long max_y = min(y_max1, y_max2);
                    if (min_y <= max_y) {
                        for (long long curr_y = min_y; curr_y <= max_y; ++curr_y) {
                            long long d1 = segments[i].dist_start + abs(curr_y - segments[i].start.y);
                            long long d2 = segments[j].dist_start + abs(curr_y - segments[j].start.y);
                            max_train_length = min(max_train_length, abs(d2 - d1));
                        }
                    }
                }
            } 
            // перпендикулярные отрезки
            else {
                long long h_start_x, h_end_x, h_y, h_dist_start, h_orig_x;
                long long v_start_y, v_end_y, v_x, v_dist_start, v_orig_y;

                if (is_i_horiz) {
                    h_start_x = x_min1;
                    h_end_x = x_max1;
                    h_y = segments[i].start.y;
                    h_dist_start = segments[i].dist_start;
                    h_orig_x = segments[i].start.x;
                    v_start_y = y_min2;
                    v_end_y = y_max2;
                    v_x = segments[j].start.x;
                    v_dist_start = segments[j].dist_start;
                    v_orig_y = segments[j].start.y;
                } else {
                    h_start_x = x_min2;
                    h_end_x = x_max2;
                    h_y = segments[j].start.y;
                    h_dist_start = segments[j].dist_start;
                    h_orig_x = segments[j].start.x;
                    v_start_y = y_min1;
                    v_end_y = y_max1;
                    v_x = segments[i].start.x;
                    v_dist_start = segments[i].dist_start;
                    v_orig_y = segments[i].start.y;
                }

                // проверка на пересечение
                if (v_x >= h_start_x && v_x <= h_end_x && h_y >= v_start_y && h_y <= v_end_y) { // те попадают ли координаты в отрезки
                    long long d1 = h_dist_start + abs(v_x - h_orig_x);
                    long long d2 = v_dist_start + abs(h_y - v_orig_y);
                    max_train_length = min(max_train_length, abs(d2 - d1));
                }
            }
        }
    }

    cout << max_train_length << "\n";
    return 0;
}