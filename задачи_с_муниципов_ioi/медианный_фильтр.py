import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n, k = map(int, input().split())

matrix = [list(map(int, input().split())) for i in range(n)]



#for row in matrix:
#    print(' '.join(map(str, row)))