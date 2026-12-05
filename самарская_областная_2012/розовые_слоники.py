import math
import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n, m = map(int, input().split())

if m < n:
    print(0)
else:
    answer = math.factorial(m) / (math.factorial(n) * math.factorial(m - n))
    print(int(answer))