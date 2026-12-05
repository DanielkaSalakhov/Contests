#include <iostream>
#include <string>
#include <vector>

using namespace std;

int count_divisors(int x) {
    int count = 0;
    for (int i = 1; i * i <= x; ++i) {
        if (x % i == 0) {
            count++;
            if (i * i != x) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    
    int n, k;
    cin >> n >> k;
    
    int current_number = 1;
    for (int i = 0; i < n; ++i) {
        string row = "";
        for (int j = 0; j < n; ++j) {
            if (count_divisors(current_number) <= k) {
                row += '*';
            } else {
                row += '.';
            }
            current_number++;
        }
        cout << row << "\n";
    }
    
    return 0;
}