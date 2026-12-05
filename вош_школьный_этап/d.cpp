#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    string s;
    cin >> s;

    int n = s.size();
    int mid = n / 2;

    string left = s.substr(0, mid);
    string right = s.substr(n - mid);

    reverse(right.begin(), right.end());

    vector<int> lettersToSwap;

    for (int i = 0; i < mid; i++) {
        if (left[i] != right[i]) {
            lettersToSwap.push_back(i);
            lettersToSwap.push_back(n - 1 - i);
        }
    }

    if (lettersToSwap.empty()) {
        cout << "1 2\n";
        return;
    }

    sort(lettersToSwap.begin(), lettersToSwap.end());
    lettersToSwap.erase(unique(lettersToSwap.begin(), lettersToSwap.end()), lettersToSwap.end());

    int idx1 = lettersToSwap.front();
    int idx2 = lettersToSwap.back();

    cout << idx1 + 1 << " " << idx2 + 1 << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);

    solve();

    return 0;
}