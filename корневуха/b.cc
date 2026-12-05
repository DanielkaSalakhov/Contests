#include <iostream>
#include <vector>

int a[100005];
int b[100005];

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n, m;
    std::cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        std::cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        std::cin >> b[i];
    }

    for (int i = 0; i < m; i++) {
        int type;
        std::cin >> type;
        
        if (type == 1) {
            int x, y, k;
            std::cin >> x >> y >> k;

            for (int q = 0; q < k; q++) {
                b[y + q] = a[x + q];
            }
        } else {
            int x_pos;
            std::cin >> x_pos;
            std::cout << b[x_pos] << "\n";
        }
    }

    return 0;
}