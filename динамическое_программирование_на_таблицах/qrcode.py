#import sys
#sys.stdin = open('input.txt', 'r')

n, m, x, y = map(int, input().split())
grid = [list(input()) for _ in range(n)]

white = [0] * m
black = [0] * m

for i in range(m):
    for j in range(n):
        if grid[j][i] == '.':
            white[i] += 1
        else:
            black[i] += 1

dp = [[float('inf'), float('inf')] for _ in range(m + 1)]

dp[0][0] = 0 # white
dp[0][1] = 0 # black

for i in range(1, m + 1):
    for lenght in range(x, y + 1):
        white_len = 0
        black_len = 0
        # update
        if i - lenght < 0:
            continue
        # пересчитываем lenght от x до y и находим сумму для белых
        for k in range(i - lenght + 1, i + 1):
            white_len += white[k - 1]
        dp[i][0] = min(dp[i][0], dp[i - lenght][1] + white_len)
        # для черных соответственно
        for k in range(i - lenght + 1, i + 1):
            black_len += black[k - 1]
        dp[i][1] = min(dp[i][1], dp[i - lenght][0] + black_len)

print(min(dp[m][0], dp[m][1]))