import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

n = int(input())

arr = []

for i in range(n):
    arr.append(int(input()))

arr.sort()

for i in range(n - 2):
    if arr[i] + arr[i + 1] > arr[i + 2]:
        print(f"{arr[i]} {arr[i + 1]} {arr[i + 2]}")
        exit(0)

print("0 0 0")