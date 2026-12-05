MOD = 998244353

a, b, r, n = map(int, input().split())

p = [0] * n
p[0] = 0
for i in range(1, n):
    p[i] = (a + b * p[i-1]) % r

freq = [0] * r
for val in p:
    freq[val] += 1

ans = 0
for w in range(r - 2):
    v = w + 2
    ans = (ans + freq[w] * freq[v]) % MOD

print(ans)