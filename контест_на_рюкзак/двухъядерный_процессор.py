import sys
sys.stdin = open('input.txt', 'r')

n = int(input())
arr = list(map(int, input().split()))

arr.sort(reverse=True)

core_1 = 0
core_2 = 0

for i in arr:
    if core_1 <= core_2:
        core_1 += i
    else:
        core_2 += i

print(max(core_1, core_2))