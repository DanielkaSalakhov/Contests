#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int k, n;
    cin >> k >> n;

    vector<int> a(k);

    for (int i = 0; i < k; i++) {
        cin >> a[i];
    }

    int rounds = 0;
    int cur_count = n;
    bool round_ended = false;

    for (int i = 0; i < k; i++) {
        if (a[i] <= cur_count) {
            cur_count -= a[i];
        }

        if (cur_count == 0) {
            rounds++;
            cur_count = n;
            round_ended = true;
        } else {
            round_ended = false;
        }
    }

    cout << rounds << "\n";

    if (round_ended) {
        cout << "0\n";
    } else {
        cout << cur_count << "\n";
    }
}