#include <iostream>
#include <vector>
#include <algorithm>

struct Femka {
    int b, i, r;
};

bool compareFemkas(const Femka& a, const Femka& b) {
    if (a.b != b.b) return a.b > b.b;
    if (a.i != b.i) return a.i > b.i;
    return a.r > b.r;
}

std::vector<int> bit;
int max_rank;

// для ранга idx обновляем максимум богатства
void update(int idx, int val) {
    for (; idx > 0; idx -= idx & -idx) {
        bit[idx] = std::max(bit[idx], val);
    }
}

// ищем максимальное богатство среди тех, чей ранг ума >= idx
int query(int idx) {
    int res = -1;
    for (; idx <= max_rank; idx += idx & -idx) {
        res = std::max(res, bit[idx]);
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<Femka> ladies(n);
    std::vector<int> intel_coords(n);

    for (int i = 0; i < n; ++i) std::cin >> ladies[i].b;
    for (int i = 0; i < n; ++i) {
        std::cin >> ladies[i].i;
        intel_coords[i] = ladies[i].i;
    }
    for (int i = 0; i < n; ++i) std::cin >> ladies[i].r;

    std::sort(intel_coords.begin(), intel_coords.end());
    intel_coords.erase(std::unique(intel_coords.begin(), intel_coords.end()), intel_coords.end());

    for (int i = 0; i < n; ++i) {
        ladies[i].i = lower_bound(intel_coords.begin(), intel_coords.end(), ladies[i].i) - intel_coords.begin() + 1;
    }
    
    max_rank = intel_coords.size();
    bit.assign(max_rank + 1, -1);

    std::sort(ladies.begin(), ladies.end(), compareFemkas);

    int run_in_window_count = 0;
    
    for (int i = 0; i < n; ) {
        int j = i;
        
        while (j < n && ladies[j].b == ladies[i].b) {
            if (query(ladies[j].i + 1) > ladies[j].r) {
                run_in_window_count++;
            }
            j++;
        }
        
        for (int k = i; k < j; ++k) {
            update(ladies[k].i, ladies[k].r);
        }
        
        i = j;
    }

    std::cout << run_in_window_count << "\n";

    return 0;
}