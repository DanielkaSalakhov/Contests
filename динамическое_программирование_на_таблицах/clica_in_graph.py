import sys
sys.stdin = open('input.txt', 'r')

n = int(input())
array = list(map(int, input().split()))

max_value = max(array)
# dp[i] - размер клики где max_value = i
dp = [0] * (max_value + 1)

# 1 - существует число
for number in array:
    dp[number] = 1

array.sort()

for i in range(len(array)):
    for j in range(i):
        if array[i] % array[j] == 0:
            dp[array[i]] = max(dp[array[i]], dp[array[j]] + 1)

print(max(dp))