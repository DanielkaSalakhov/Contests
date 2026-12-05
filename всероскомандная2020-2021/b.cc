#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    ll n;
    ll L;
    cin >> n >> L;

    vector<ll> x(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }

    sort(x.begin(), x.end());

    // представим круг как отрезок
    vector<ll> a(2 * n);
    for (int i = 0; i < n; i++) {
        a[i] = x[i];
        a[i + n] = x[i] + L;
    }

    ll total_triagnles = (n * (n - 1) * (n - 2) * 1LL) / 6;
    // !3 = 6
    // n всех вершин на n - 1(одной меньше) на n - 2 вершин

    // пойдем от противного
    // лучше считать треугольники которые нам не подходят
    // те такие чтобы все 3 вершины лежали по одну сторону от диаметра
    // тк начиная с прямоугольного треугольника диаметр будет пересекать середину окружности
    ll max_distance = (L - 1) / 2;
    ll bad_triangles = 0;

    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j < 2 * n && a[j] - a[i] <= max_distance) {
            j++;
        }
        ll k = (j - 1) - i;
        // k - колво точек между указателями i и j не считая точку отсчета те i
        
        if (k >= 2) {
            bad_triangles += (k * (k - 1)) / 2; 
        }
    }

    ll ans = total_triagnles - bad_triangles;
    
    cout << ans << "\n";

    return 0;
}