#include <iostream>
#include <string>
#include <vector>
#include <deque>

struct Blades {
    std::deque<int> left;
    std::deque<int> right;

    void balance() {
        int total = left.size() + right.size();
        int target_left = total / 2;

        while (left.size() < target_left) {
            left.push_back(right.front());
            right.pop_front();
        }
        while (left.size() > target_left) {
            right.push_front(left.back());
            left.pop_back();
        }
    }

    void add(int x) {
        right.push_back(x);
        balance();
    }

    void take() {
        if (!right.empty()) {
            right.pop_back();
            balance();
        }
    }

    void mum() {
        if (left.size() + right.size() < 2) return;

        std::swap(left, right);
        balance();
    }

    void print() {
        std::cout << left.size() + right.size() << "\n";
        bool first = true;
        for (int x : left) {
            if (!first) std::cout << " ";
            std::cout << x;
            first = false;
        }
        for (int x : right) {
            if (!first) std::cout << " ";
            std::cout << x;
            first = false;
        }
        std::cout << "\n";
    }
};

int main() {
    freopen("kenobi.in", "r", stdin);
    freopen("kenobi.out", "w", stdout);

    int n;
    std::cin >> n;

    Blades blades;
    std::string cmd;
    for (int i = 0; i < n; ++i) {
        std::cin >> cmd;
        if (cmd == "add") {
            int x;
            std::cin >> x;
            blades.add(x);
        } else if (cmd == "take") {
            blades.take();
        } else if (cmd == "mum!") {
            blades.mum();
        }
    }
    blades.print();

    return 0;
}