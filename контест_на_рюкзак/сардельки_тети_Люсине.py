import sys
sys.stdin = open('input.txt', 'r')

n, k = map(int, input().split())

a = list(map(int, input().split()))
b = list(map(int, input().split()))

total = sum(a) + sum(b)
dp = [-1] * (total + 1)
# w = количество сарелек, dp[w] = максимальное количество мяса
dp[0] = 0

for i in range(n):
    meat = a[i]
    salooo = b[i]

    for w in range(total, meat + salooo - 1, -1):
        if dp[w - meat - salooo] != -1:
            dp[w] = max(dp[w], dp[w - meat - salooo] + meat)

answer = ""

for w in range(k, total + 1):
    if dp[w] != -1:
        percent = dp[w] / w * 100
        if percent >= 70:
            answer = "Outstanding"
            break
        elif percent >= 50 and answer != "Outstanding":
            answer = "Good Quality"
        elif percent < 50 and answer != "Outstanding" and answer != "Good Quality":
            answer = "Low Quality"

if answer != "":
    print(answer)
else:
    print("Reject")