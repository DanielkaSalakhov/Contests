import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

a, b = map(int, input().split())

sum = b + a
count = 0

while sum < 180:
    sum += a
    count += 1

print(count)