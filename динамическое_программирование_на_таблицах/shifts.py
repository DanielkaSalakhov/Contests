import sys
sys.stdin = open('input.txt', 'r')

n, m = map(int, input().split())
table = [input().strip() for _ in range(n)]

ans = float('inf')

dp = [[0] * m for _ in range(n)]

for row in range(n):
    for col in range(m):
        min_dist = float('inf')
        
        for j in range(m):
            if table[row][j] == '1':
                dist = min(abs(col - j), m - abs(col - j))
                if dist < min_dist:
                    min_dist = dist
        
        dp[row][col] = min_dist # type: ignore

for j in range(m):
    total = sum(dp[i][j] for i in range(n))
    if total < ans:
        ans = total

print(ans if ans != float('inf') else -1)