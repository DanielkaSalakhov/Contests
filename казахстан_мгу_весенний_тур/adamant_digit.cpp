#include <iostream>

int main() {
    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int N;
    std::cin >> N;

    int len = (N + 8) / 9; // длина
    int digit = (N - 1) % 9 + 1; // цифра с повтором

    for (int i = 0; i < len; i++) {
        std::cout << digit;
    }
}