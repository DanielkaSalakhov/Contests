#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    cin >> n;

    vector<int> l(n);
    int total_sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> l[i];
        total_sum += l[i];
    }

    // dirty[x][y] = true, если клетка потенциально закрашена
    vector<vector<bool>> dirty(total_sum + 1, vector<bool>(total_sum + 1, false));

    for (int i = 0; i < n; i++) {
        // рюкзак для всех пружин, кроме i-й
        vector<bool> dp(total_sum + 1, false);
        dp[0] = true;

        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            for (int s = total_sum; s >= l[j]; s--) {
                if (dp[s - l[j]]) {
                    dp[s] = true;
                }
            }
        }

        // вычислили все возможные суммы по х без i-ой пружины
        // сумма всех остальных пружин = total_sum - l[i]

        // А - сумма по х
        // B - сумма по у

        int rest_sum = total_sum - l[i];

        for (int A = 0; A <= rest_sum; A++) {
            if (dp[A]) {
                int B = rest_sum - A;

                // по горизонтали
                for (int k = 1; k <= l[i]; k++) {
                    dirty[A + k][B] = true;
                }

                // по вертикали
                for (int k = 1; k <= l[i]; k++) {
                    dirty[A][B + k] = true;
                }
            }
        }
    }

    long long dirty_count = 0;
    for (int x = 0; x <= total_sum; x++) {
        for (int y = 0; y <= total_sum; y++) {
            if (dirty[x][y]) {
                dirty_count++;
            }
        }
    }

    cout << dirty_count << "\n";

    return 0;
}