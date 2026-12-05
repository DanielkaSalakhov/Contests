#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

struct Point {
    long long x, y;
};

int n;
long long k;
std::vector<Point> points;

// считаем количество пар, чтобы отсекать слишком большие D
// D - наша догадка(k)
long long count_pairs_shortcut(long long D) {
    long long count = 0;
    
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            long long dx = points[j].x - points[i].x;
            
            // если расстояние по X уже больше D, то манхэттенское
            // расстояние (dx + dy) точно будет больше D
            // массив отсортирован по X, для следующих точек разница dx будет только расти
            // можем прекратить перебор для текущей точки i
            if (dx > D) {
                break;
            }
            
            long long dy = abs(points[j].y - points[i].y);
            if (dx + dy <= D) {
                count++;
            }
        }
        // если мы насчитали k пар или больше, можно не считать дальше
        if (count >= k) return count;
    }
    return count;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    
    std::cin >> n >> k;
    
    points.resize(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> points[i].x >> points[i].y;
    }
    
    // cортируем точки по координате X
    std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });
    
    long long low = 0;
    long long high = 400000005; // 2 * 10^8 + 2 * 10^8
    long long ans = high;
    
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        
        if (count_pairs_shortcut(mid) >= k) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    
    std::cout << ans << "\n";
    
    return 0;
}