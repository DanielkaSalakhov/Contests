from itertools import product

n, k = map(int, input().split())

s = ""

for i in range(k):
    s += str(i)

for j in product(s, repeat = n):
    print("".join(j))