#import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

n = int(input())
graph = [list(map(int, input().split())) for i in range(n)]

min_sum = float("inf")

ans = (0, 1, 2)

for i in range(n):
    for j in range(i + 1, n):
        for k in range(j + 1, n):
            cur_sum = graph[i][j] + graph[j][k] + graph[k][i]
            if cur_sum < min_sum:
                min_sum = cur_sum
                ans = (i + 1, j + 1, k + 1)

print(*ans)