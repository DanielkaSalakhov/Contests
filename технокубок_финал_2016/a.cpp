#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

const ll INF = 1000000000;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int days = INF;

    for (int start = 0; start < n; start++) {
        int currentX = 1;
        int solvedOnX = 0;

        for (int i = start; i < n; i++) {
            int needed = currentX - solvedOnX;

            if (a[i] >= needed) {
                currentX++;
                solvedOnX = 0;
            } else {
                solvedOnX += a[i];
            }

            if (currentX == k) {
                int daysSpent = i - start + 1;
                days = min(days, daysSpent);
                break;
            }
        }
    }

    if (days == INF) {
        cout << -1 << "\n";
    } else {
        cout << days << "\n";
    }
}