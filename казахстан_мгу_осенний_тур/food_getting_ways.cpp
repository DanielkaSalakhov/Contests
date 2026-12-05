#include <iostream>
#include <vector>
#include <string>

static const long long MOD = 1000000007;

int main() {
    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int N;
    std::cin >> N;

    std::string s;
    std::cin >> s;

    std::vector<std::vector<long long>> dp(N + 1, std::vector<long long>(2, 0));

    dp[0][0] = 1;

    for (int i = 0; i < N; i++) {
        // go straight
        dp[i + 1][0] = (dp[i + 1][0] + dp[i][0]) % MOD;
        dp[i + 1][1] = (dp[i + 1][1] + dp[i][1]) % MOD;

        // go diagonal
        if (s[i] == '\\') {
            // up -> down
            dp[i + 1][1] = (dp[i + 1][1] + dp[i][0]) % MOD;
        } else if (s[i] == '/') {
            // down -> up
            dp[i + 1][0] = (dp[i + 1][0] + dp[i][1]) % MOD;
        }
    }

    std::cout << dp[N][1] << "\n";
    return 0;
}
