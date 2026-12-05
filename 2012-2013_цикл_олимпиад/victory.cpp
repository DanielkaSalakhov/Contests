#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

int countLeft(const std::vector<int>& p) {
    int count = 0;
    for (int i = 0; i < p.size(); i++) {
        for (int j = 0; j < i; j++) {
            if (p[j] > p[i]) {
                count++;
            }
        }
    }
    return count;
}

int countRight(const std::vector<int>& p) {
    int count = 0;
    int n = p.size();
    for (int i = n - 1; i >= 0; i--) {
        for (int j = n - 1; j < i; j++) {
            if (p[j] > p[i]) {
                count++;
            }
        }
    }
    return count;
}


int main() {

}