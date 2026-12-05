#include <iostream>
#include <vector>
#include <algorithm>

bool checkCover(const std::vector<int>& stampMasks, int h, int w, int H, int W) {
    int targetMask = (1 << W) - 1;

    // храним маску каждой строки
    std::vector<int> grid(H, 0);

    int maxDeltaH = H - h;
    int maxDeltaW = W - w;

    // ставим штампы везде где можем
    for (int dh = 0; dh <= maxDeltaH; dh++) {
        for (int dw = 0; dw <= maxDeltaW; dw++) {
            for (int i = 0; i < h; i++) {
                grid[i + dh] |= (stampMasks[i] << dw);
                // << dw - сдвиг вправо на dw столбцов
                // i + dh - сдвиг вниз на dh строк
                // |= - ставим штамп тк побитовое или работает также
            }
        }
    }

    // каждая строка без нулей
    for (int i = 0; i < H; i++) {
        if (grid[i] != targetMask) {
            return false;
        }
    }

    return true;
}

void solve() {
    int h, w;
    std::cin >> h >> w;

    std::vector<int> stampMasks(h, 0);

    // считываем и переводим в битовую маску
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            char sym;
            std::cin >> sym;
            if (sym == 'X') {
                stampMasks[i] |= (1 << j);
            }
        }
    }

    // перебираем прибавки к высоте и ширине
    for (int dh = 0; dh <= h; dh++) {
        for (int dw = 0; dw <= w; dw++) {
            int H = h + dh;
            int W = w + dw;

            if (checkCover(stampMasks, h, w, H, W)) {
                std::cout << H << " " << W << "\n";
                return;
            }
        }
    }
    
    std::cout << h << " " << w << "\n";
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);

    solve();
}