#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

ll getMediana() {

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("median.out", "w", stdout);

    int n, k;
    cin >> n >> k;

    vector<vector<ll>> matrix(n, vector<ll>(n));

    vector<vector<ll>> ans(n - k + 1, vector<ll>(n - k + 1));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }
    
    // sliding window k * k

    ll sz = n - k + 1;

    for (int i = 0; i < sz; i++) {
        for (int j = 0; j < sz; j++) {
            
        }
    }
}