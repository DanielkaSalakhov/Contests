import sys
sys.stdin = open('input.txt', 'r')

n1, n2, k1, k2 = map(int, input().split())

module = 10**8

dp = [[[0, 0] for _ in range(n2 + 1)] for _ in range(n1 + 1)]

dp[0][0][0] = 1 # dp[][][0] - пехотинцы
dp[0][0][1] = 1 # dp[][][1] - всадники

for i in range(n1 + 1):
    for j in range(n2 + 1):
        # 0
        for k in range(1, k1 + 1):
            if i - k >= 0:
                dp[i][j][0] = (dp[i][j][0] + dp[i - k][j][1]) % module
        # 1
        for k in range(1, k2 + 1):
            if i - k >= 0:
                dp[i][j][1] = (dp[i][j][1] + dp[i][j - k][0]) % module
    
result = (dp[n1][n2][0] + dp[n1][n2][1]) % module
print(result)