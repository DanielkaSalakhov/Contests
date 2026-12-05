#include <iostream>
#include <vector>
#include <algorithm>

struct Element {
    int a;
    int c;
    int id;
};

bool compareElements(const Element& e1, const Element& e2) {
    if (e1.a != e2.a) {
        return e1.a < e2.a;
    }

    return e1.id < e2.id;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;

    std::vector<Element> elements(n);
    std::vector<std::vector<int>> color_groups(200001);

    for (int i = 0; i < n; i++) {
        std::cin >> elements[i].a >> elements[i].c;
        elements[i].id = i;
        // запоминаем порядок чисел
        color_groups[elements[i].c].push_back(elements[i].a);
    }

    // копия + сортирровка
    std::vector<Element> sorted_elements = elements;
    std::sort(sorted_elements.begin(), sorted_elements.end(), compareElements);

    // группируем значения из отсортированного массива
    std::vector<std::vector<int>> sorted_color_groups(200001);
    for (int i = 0; i < n; i++) {
        sorted_color_groups[sorted_elements[i].c].push_back(sorted_elements[i].a);
    }

    // для каждого цвета последовательность должна остаться прежней
    bool possible = true;
    for (int i = 1; i <= 200000; i++) {
        if (color_groups[i] != sorted_color_groups[i]) {
            possible = false;
            break;
        }
    }

    if (possible) {
        std::cout << "YES" << std::endl;
    } else {
        std::cout << "NO" << std::endl;
    }

    return 0;
}