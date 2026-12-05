#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Segment {
    int l, r;
};

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> x(2 * n);
    vector<int> segmentsLen(2*n - 1);

    for (int i = 0; i < 2 * n; i++) {
        cin >> x[i];
    }
    
    for (int i = 0; i < 2*n-1; i++) {
        segmentsLen[i] = x[i+1] - x[i];
    }

    
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    solve();
}