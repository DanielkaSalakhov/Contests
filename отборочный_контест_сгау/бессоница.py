import sys
import math
sys.setrecursionlimit(2000)
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

k = int(input())

dict = {}

def count(n):
    if n == 1:
        return 1

    if n in dict:
        return dict[n]

    total = 1

    for i in range(2, int(math.sqrt(n)) + 1):
        if n % i == 0:
            total += count(n // i)

    dict[n] = total
    return total

print(count(k))