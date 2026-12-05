#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> h(n);
    for (int i = 0; i < n; ++i) {
        cin >> h[i];
    }

    string directions;
    cin >> directions;

    vector<int> ans(n, 0);
    vector<int> stack; // стек для хранения индексов

    // --- Проход 1: Считаем видимость для тех, кто смотрит ВЛЕВО ('L') ---
    for (int i = 0; i < n; ++i) {
        if (directions[i] == 'L') {
            int count = 0;
            // Смотрим на элементы в стеке с конца (с вершины)
            int j = stack.size() - 1;
            while (j >= 0 && h[stack[j]] <= h[i]) {
                count++;
                // Хитрость: мы можем "перепрыгивать" элементы, которые уже скрыты
                // Но так как нам все равно нужно поддерживать монотонность для будущего,
                // мы просто симулируем подсчет.
                j--;
            }
            if (j >= 0) {
                count++; // Последний видимый солдат, который строго выше h[i]
            }
            ans[i] = count;
        }

        // Поддерживаем монотонно убывающий стек для следующих элементов
        while (!stack.empty() && h[stack.back()] <= h[i]) {
            stack.pop_back();
        }
        stack.push_back(i);
    }

    stack.clear();

    // --- Проход 2: Считаем видимость для тех, кто смотрит ВПРАВО ('R') ---
    for (int i = n - 1; i >= 0; --i) {
        if (directions[i] == 'R') {
            int count = 0;
            int j = stack.size() - 1;
            while (j >= 0 && h[stack[j]] <= h[i]) {
                count++;
                j--;
            }
            if (j >= 0) {
                count++;
            }
            ans[i] = count;
        }

        while (!stack.empty() && h[stack.back()] <= h[i]) {
            stack.pop_back();
        }
        stack.push_back(i);
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}