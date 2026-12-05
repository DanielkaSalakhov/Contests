import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())
a = list(map(int, input().split()))
# k = количетво камней
# 2 кучки - j, k-j
# из k-1 в (j-1)(k-j-1) = k-2 | => каждый ход уменьшает общее количество на 1
total_moves = sum(a[i] - 1 for i in range(n))

if total_moves % 2 == 1:
    print("Constantine")
else:
    print("Mike")