#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

class Window {
    int k;
    const std::vector<std::vector<int>> &a;

    int met[1000000000] = {};

    public:
    Window(int _k, const std::vector<std::vector<int>> &_a) : k(_k), a(_a) {
        memset(met, 0, sizeof(met));
    }

    void init(int x, int y) {
        memset(met, 0, sizeof(met));
        for (int i = 0; i < k; i++)
            for (int j = 0; j < k; j++)
                met[a[x + i][y + j]]++;
    }

    void moveRight(int x, int y) {
        for (int i = 0; i < k; i++) {
            met[a[x + i][y - 1]]--;
            met[a[x + i][y + k - 1]]++;
        }
    }

    void moveDown(int x, int y) {
        for (int j = 0; j < k; j++) {
            met[a[x - 1][y + j]]--;
            met[a[x + k - 1][y + j]]++;
        }
    }

    int getMedian() {
        int count = 0;
        int target = (k * k) / 2 + 1;
        for (int value = 0; value < 256; value++) {
            count += met[value];
            if (count >= target)
                return value;
        }
        return -1;
    }
};

int main() {
    freopen("median.in", "r", stdin);
    freopen("median.out", "w", stdout);

    int n, k;

    std::cin >> n >> k;

    std::vector<std::vector<int>> a(n, std::vector<int>(n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cin >> a[i][j];
        }
    }

    int size = n - k + 1;

    Window window(k, a);

    // Window currentWindow = window;
    // вместо копирования сдвигаем в начало строк и двигаем
    for (int i = 0; i < size; i++) {
        window.init(i, 0);
        std::cout << window.getMedian() << " ";
        for (int j = 1; j < size; j++) {
            window.moveRight(i, j);
            std::cout << window.getMedian() << " ";
        }
        std::cout << "\n";
    }

    return 0;
}