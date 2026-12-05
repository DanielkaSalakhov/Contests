n = int(input())
old = list(map(int, input().split()))
new = list(map(int, input().split()))

p = old[0]
a = old[1:]
q = new[0]
b = new[1:]

totalA = sum(a)

dp_min = [float('inf')] * (totalA + 1)
dp_max = [-float('inf')] * (totalA + 1)
dp_min[0] = 0
dp_max[0] = 0

for i in range(n):
    for x in range(totalA, a[i] - 1, -1):
        if dp_min[x - a[i]] != float('inf'):
            dp_min[x] = min(dp_min[x], dp_min[x - a[i]] + b[i])
            dp_max[x] = max(dp_max[x], dp_max[x - a[i]] + b[i])

for x in range(p, totalA + 1):
    if dp_min[x] < q and dp_min[x] != float('inf'):
        mask = [0] * n
        cur_a = x
        cur_b = dp_min[x]
        for i in range(n - 1, -1, -1):
            if cur_a >= a[i] and dp_min[cur_a - a[i]] + b[i] == cur_b:
                mask[i] = 1
                cur_a -= a[i]
                cur_b -= b[i]
        print("NO")
        print("".join(map(str, mask)))
        exit()

for x in range(0, p):
    if dp_max[x] >= q and dp_max[x] != -float('inf'):
        mask = [0] * n
        cur_a = x
        cur_b = dp_max[x]
        for i in range(n - 1, -1, -1):
            if cur_a >= a[i] and dp_max[cur_a - a[i]] + b[i] == cur_b:
                mask[i] = 1
                cur_a -= a[i]
                cur_b -= b[i]
        print("NO")
        print("".join(map(str, mask)))
        exit()

print("YES")