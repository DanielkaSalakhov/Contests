#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    int n, k;
    cin >> n >> k;

    vector<int> a(k);
    for (int i = 0; i < k; i++) {
        cin >> a[i];
    }

    int bestI = 1;
    int bestFriendCount = 0;
    int friendCount = 0;
    int aIdx = 0;

    for (int i = 1; i <= n; i++) {
        if (aIdx < k && a[aIdx] == i) {
            friendCount++;
            aIdx++;
        }

        // (friendCount / i) ^ (bestFriendCount / bestI)
        if (i == 1 || (ll)friendCount * bestI > (ll)bestFriendCount * i) {
            bestI = i;
            bestFriendCount = friendCount;
        }
    }

    for (int i = 1; i <= n; i++) {
        if (i <= bestI) {
            cout << 1;
        } else {
            cout << 0;
        }
        cout << (i == n ? "" : " ");
    }
    cout << "\n";

    return 0;
}
