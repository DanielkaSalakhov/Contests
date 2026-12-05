#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
    long long u;
    int type;
    long long v1, v2;

    bool operator<(const Event& other) const {
        if (u != other.u) return u < other.u;
        return type > other.type; 
    }
};

std::vector<int> T;

void update(int ind, int L, int R, int pos, int val)
{
    if (L == R) {
        T[ind] += val;
        return;
    }

    int d = (L + R) / 2;
    if (pos <= d)
        update(ind * 2, L, d, pos, val);
    else
        update(ind * 2 + 1, d + 1, R, pos, val);
    T[ind] = T[ind * 2] + T[ind * 2 + 1];
}

int get_sum(int ind, int L, int R, int i, int j)
{
    if (i > j) return 0;
    if (L == i && R == j) return T[ind];

    int d = (L + R) / 2;
    return get_sum(ind * 2, L, d, i, std::min(j, d)) +
           get_sum(ind * 2 + 1, d + 1, R, std::max(i, d + 1), j);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<Event> events;
    std::vector<long long> coords_v;

    long long x_prev, y_prev;
    if (n > 0) {
        std::cin >> x_prev >> y_prev;
    }
    long long u_prev = x_prev + y_prev;
    long long v_prev = x_prev - y_prev;
    coords_v.push_back(v_prev);

    for (int i = 1; i < n; ++i) {
        long long x_curr, y_curr;
        std::cin >> x_curr >> y_curr;
        long long u_curr = x_curr + y_curr;
        long long v_curr = x_curr - y_curr;
        
        coords_v.push_back(v_curr);

        if (v_curr == v_prev) {  // горизонтальный в осях u, v
            long long u_min = std::min(u_prev, u_curr);
            long long u_max = std::max(u_prev, u_curr);
            events.push_back(Event{u_min, 3, v_curr, v_curr});
            events.push_back(Event{u_max, 1, v_curr, v_curr});
        } else {  // вертикальный в осях u, v
            long long v_min = std::min(v_prev, v_curr);
            long long v_max = std::max(v_prev, v_curr);
            events.push_back(Event{u_curr, 2, v_min, v_max});
        }
        u_prev = u_curr;
        v_prev = v_curr;
    }
    // добавил сжатие координат
    std::sort(coords_v.begin(), coords_v.end());
    coords_v.erase(std::unique(coords_v.begin(), coords_v.end()), coords_v.end());

    int m = coords_v.size();
    if (m > 0) T.assign(4 * m + 1, 0);

    std::sort(events.begin(), events.end());

    long long count = 0;

    for (auto& e : events) {
        if (e.type == 3) {  // ADD
            int pos = std::lower_bound(coords_v.begin(), coords_v.end(), e.v1) - coords_v.begin();
            update(1, 0, m - 1, pos, 1);
        } else if (e.type == 1) {  // REMOVE
            int pos = std::lower_bound(coords_v.begin(), coords_v.end(), e.v1) - coords_v.begin();
            update(1, 0, m - 1, pos, -1);
        } else if (e.type == 2) {  // QUERY
            int L_rank = std::lower_bound(coords_v.begin(), coords_v.end(), e.v1 + 1) - coords_v.begin();
            int R_rank = std::upper_bound(coords_v.begin(), coords_v.end(), e.v2 - 1) - coords_v.begin() - 1;
            if (L_rank <= R_rank) {
                count += get_sum(1, 0, m - 1, L_rank, R_rank);
            }
        }
    }

    std::cout << count << "\n";
    return 0;
}