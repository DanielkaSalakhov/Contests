#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool complimentarny(char& a, char& b) {
    return (a == 'A' && b == 'U') || (a == 'U' && b == 'A') ||
           (a == 'C' && b == 'G') || (a == 'G' && b == 'C') ||
           (a == 'G' && b == 'U') || (a == 'U' && b == 'G');
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    string s;
    cin >> s;

    int n = s.length();

    vector<vector<int>> dp(n, vector<int>(n, 0));
    // dp[i][j] - макс длина последовательности с позициями от i до j
    // позиция первого нуклеотида в s
    // позиция последнего нуклеотида в s

    int ans = 0;

    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            if (complimentarny(s[i], s[j])) {
                dp[i][j] = dp[i + 1][j - 1] + 1;
            }

            if (j - i >= 6) { // перенес проверку на расстояние между отрезками
                int k = min(dp[i][j], (j - i - 4) / 2);
                ans = max(ans, k);
            }
        }
    }

    cout << ans << "\n";
}