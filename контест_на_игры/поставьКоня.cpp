#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int T;
    cin >> T;

    vector<int> boards(T);

    for (int i = 0; i < T; i++) {
        cin >> boards[i];
    }

    for (int i : boards) {
        if (i % 2 == 0) {
            cout << "1\n";
        } else {
            cout << "0\n";
        }
    }

    return 0;
}