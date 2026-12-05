import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())
a = list(map(int, input().split()))

max_moves = max(a)

if max_moves % 2 == 0:
    print("Constantine")
else:
    print("Mike") 