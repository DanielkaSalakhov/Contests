import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())
c = [0] + list(map(int, input().split()))

# dp[i] - минимум прыжков до точки i
# i - номер точки
dp = [float("inf")] * (n + 1)
dp[1] = 0

for i in range(2, n + 1):
    dp[i] = dp[i - 1] + 1

    for j in range(1, i):
        if c[j] == c[i]:
            dp[i] = min(dp[i], dp[j] + 1)

print(dp[n])