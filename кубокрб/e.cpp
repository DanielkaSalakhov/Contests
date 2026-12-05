#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <algorithm>

using namespace std;

const int INF = 1000000000;

bool isPalindrome(string_view &sub) {
    int len = sub.length();
    for (int i = 0; i < len / 2; ++i) {
        if (sub[i] != sub[len - 1 - i]) {
            return false;
        }
    }
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    string s;
    cin >> s;

    int n = s.length();
    string_view sv(s);

    vector<int> dp(n + 1, INF);
    dp[0] = 0;

    for (int i = 0; i <= n; i++) {
        dp[i + 1] = min(dp[i + 1], dp[i] + 1);
        
        for (int len = 1; i - len >= 0 && i + len <= n; len++) {
            string_view sub = sv.substr(i - len, 2 * len);
            if (isPalindrome(sub)) {
                dp[i + len] = min(dp[i + len], dp[i] + 1);
            }
        }
    }

    cout << dp[n] << "\n";

    return 0;
}