#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

typedef long long ll;

using namespace std;
/*
ll MEX(const vector<ll>& arr) {
    ll n = arr.size();
    vector<bool> present(n + 1, false);

    for (ll num : arr) {
        if (num >= 0 && num <= n) {
            present[num] = true;
        }
    }

    for (ll i = 0; i <= n; ++i) {
        if (!present[i]) {
            return i;
        }
    }

    return n;
}

ll XOR(const vector<ll>& arr) {
    ll result = 0;
    for (ll num : arr) {
        result ^= num;
    }
    return result;
}
*/
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t;
    cin >> t;

    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;

        vector<ll> a(n);
        for (int j = 0; j < n; j++) {
            cin >> a[j];
        }

        int ones = 0;
        for (ll num : a) {
            if (num == 1) {
                ones++;
            } else {
                break;
            }
        }

        if (n == ones) {
            if (n % 2 == 0) {
                cout << "Second\n";
            } else {
                cout << "First\n";
            }
        } else {
            if (ones % 2 == 0) {
                cout << "First\n";
            } else {
                cout << "Second\n";
            }
        }
    }

    return 0;
}