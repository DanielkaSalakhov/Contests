#import sys
#sys.stdin = open('input.txt', 'r')

T = int(input())
array = [0] * (T + 1)

for i in range(T):
    n, m = map(int, input().split())
    if i == 0:
        array[0] = n
    # m_i = i + 1 по условию
    array[i + 1] = m

# dp[i][j] = количество операций, i = 1-ая матрица, j = последняя матрица
dp = [[0] * (T + 1) for i in range(T + 1)]

for lenght in range(2, T + 1):
    for i in range(1, T + 1):
        j = i + lenght - 1
        if j > T:
            # index out of range
            continue
        dp[i][j] = float('inf') # type: ignore
        for k in range(i, j):
            nj = array[i - 1]
            wj = array[j]
            wk = array[k]

            operations = dp[i][k] + dp[k + 1][j] + nj * wj * wk
            if operations < dp[i][j]:
                dp[i][j] = operations

print(dp[1][T])