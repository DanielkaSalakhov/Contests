import sys
sys.stdin = open('input.txt', 'r')

n, m = map(int, input().split())
knap = []

for _ in range(m):
    a, b = map(int, input().split())
    knap.append((b, a))

knap.sort(reverse=True)

total = 0
remaining = n

for b_i, a_i in knap:
    took = min(a_i, remaining)
    total += took * b_i
    remaining -= took

    if remaining == 0:
        break

print(total)