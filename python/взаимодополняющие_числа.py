import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())

arr = []

for k in range(n):
    s = input().strip()
    if len(set(s)) == len(s):
        arr.append(s)

answer = 0

for i in range(len(arr)):
    for j in range(i + 1, len(arr)):
        combined = arr[i] + arr[j]
        if len(combined) == 10 and len(set(combined)) == 10:
            answer += 1

print(answer)